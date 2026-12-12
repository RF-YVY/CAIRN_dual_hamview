#include "CairnChannelBots.h"
#include "graphics/CairnClock.h"
#include "mesh/Throttle.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <Preferences.h>
#include <WiFi.h>
#include <cctype>
#include <cmath>
#include <freertos/queue.h>
#include <freertos/task.h>

extern const uint8_t botCertificatesStart[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t botCertificatesEnd[] asm("_binary_x509_crt_bundle_end");

namespace CairnChannelBots
{
namespace
{
struct WeatherJob {
    Reply reply;
    char zip[6];
};

QueueHandle_t jobs = nullptr, replies = nullptr;
struct Settings {
    uint8_t enabled;
    char location[MAX_LOCATION_BYTES + 1];
};
Settings settings{};
bool active = false, weatherPending = false;
uint32_t generation = 0;
uint32_t lastTest = 0, lastWeather = 0;
bool sentTest = false, requestedWeather = false;

int getJson(const char *url, JsonDocument &data, const JsonDocument &filter)
{
    NetworkClientSecure client;
    client.setCACertBundle(botCertificatesStart, botCertificatesEnd - botCertificatesStart);
    client.setHandshakeTimeout(6);
    HTTPClient http;
    http.useHTTP10(true);
    http.setConnectTimeout(5000);
    http.setTimeout(5000);
    if (!http.begin(client, url))
        return -1;
    const int status = http.GET();
    if (status == HTTP_CODE_OK && deserializeJson(data, http.getStream(), DeserializationOption::Filter(filter)))
        return -1;
    return status;
}

const char *conditions(int code)
{
    switch (code) {
    case 0: return "clear";
    case 1: case 2: return "partly cloudy";
    case 3: return "cloudy";
    case 45: case 48: return "fog";
    case 51: case 53: case 55: return "drizzle";
    case 56: case 57: case 66: case 67: return "freezing rain";
    case 61: case 63: case 65: case 80: case 81: case 82: return "rain";
    case 71: case 73: case 75: case 77: case 85: case 86: return "snow";
    case 95: case 96: case 99: return "storms";
    default: return "";
    }
}

void fetchWeather(WeatherJob &job)
{
    auto &text = job.reply.text;
    snprintf(text, sizeof(text), "WX %s unavailable. Try again later.", job.zip);
    if (WiFi.status() != WL_CONNECTED || !CairnClock::timeSynchronized())
        return;

    char url[320];
    snprintf(url, sizeof(url), "https://api.zippopotam.us/us/%s", job.zip);
    JsonDocument zipData, zipFilter;
    zipFilter["places"][0]["latitude"] = true;
    zipFilter["places"][0]["longitude"] = true;
    const int status = getJson(url, zipData, zipFilter);
    if (status == HTTP_CODE_NOT_FOUND) {
        snprintf(text, sizeof(text), "WX %s: ZIP code not found.", job.zip);
        return;
    }
    if (status != HTTP_CODE_OK)
        return;
    const JsonObjectConst place = zipData["places"][0];
    if (!place["latitude"].is<const char *>() || !place["longitude"].is<const char *>())
        return;
    const double latitude = place["latitude"].as<double>();
    const double longitude = place["longitude"].as<double>();

    snprintf(url, sizeof(url),
             "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
             "&current=temperature_2m,weather_code&daily=temperature_2m_max,temperature_2m_min,weather_code"
             "&temperature_unit=fahrenheit&timezone=auto&forecast_days=2",
             latitude, longitude);
    JsonDocument weather, filter;
    filter["current"]["temperature_2m"] = true;
    filter["current"]["weather_code"] = true;
    filter["daily"]["temperature_2m_max"][0] = true;
    filter["daily"]["temperature_2m_min"][0] = true;
    filter["daily"]["weather_code"][0] = true;
    if (getJson(url, weather, filter) != HTTP_CODE_OK)
        return;

    const JsonVariantConst now = weather["current"]["temperature_2m"];
    const JsonVariantConst high = weather["daily"]["temperature_2m_max"][1];
    const JsonVariantConst low = weather["daily"]["temperature_2m_min"][1];
    if (!now.is<float>() || !high.is<float>() || !low.is<float>())
        return;
    const char *current = conditions(weather["current"]["weather_code"] | -1);
    const char *tomorrow = conditions(weather["daily"]["weather_code"][1] | -1);
    if (!*current || !*tomorrow)
        return;
    snprintf(text, sizeof(text), "%s Now %.0fF %s. Tmrw %.0f/%.0fF %s.", job.zip, now.as<double>(), current,
             high.as<double>(), low.as<double>(), tomorrow);
}

void weatherWorker(void *)
{
    WeatherJob job;
    for (;;) {
        if (xQueueReceive(jobs, &job, portMAX_DELAY) == pdTRUE) {
            fetchWeather(job);
            xQueueSend(replies, &job.reply, portMAX_DELAY);
        }
    }
}

bool prepare()
{
    if (!replies)
        replies = xQueueCreate(2, sizeof(Reply));
    if (!replies)
        return false;
    if (!jobs) {
        jobs = xQueueCreate(1, sizeof(WeatherJob));
        if (!jobs)
            return false;
        if (xTaskCreate(weatherWorker, "mesh-wx", 8192, nullptr, 1, nullptr) != pdPASS) {
            vQueueDelete(jobs);
            jobs = nullptr;
            return false;
        }
    }
    return true;
}
} // namespace

void begin()
{
    Preferences prefs;
    if (!prefs.begin("cairn_bots", true))
        return;
    if (prefs.getBytesLength("settings") == sizeof(settings))
        prefs.getBytes("settings", &settings, sizeof(settings));
    else
        settings.enabled = prefs.getBool("enabled", false);
    settings.location[MAX_LOCATION_BYTES] = '\0';
    if (settings.enabled)
        active = prepare();
}

bool enabled()
{
    return active;
}

const char *location()
{
    return settings.location;
}

bool save(bool value, const char *location)
{
    while (isspace(static_cast<unsigned char>(*location)))
        ++location;
    size_t length = strlen(location);
    while (length && isspace(static_cast<unsigned char>(location[length - 1])))
        --length;
    if (length > MAX_LOCATION_BYTES)
        return false;
    Settings next{value, {}};
    memcpy(next.location, location, length);
    Preferences prefs;
    if ((value && !prepare()) || !prefs.begin("cairn_bots", false) ||
        prefs.putBytes("settings", &next, sizeof(next)) != sizeof(next))
        return false;
    settings = next;
    if (active != value) {
        active = value;
        ++generation;
    }
    return true;
}

void receive(uint8_t index, const ChannelDetails &channel, const char *text, const char *nodeName,
             double latitude, double longitude)
{
    if (!active || !replies)
        return;
    const char *body = strstr(text, ": ");
    if (!body)
        return;
    body += 2; // MeshCore carries channel messages as "Sender: message".
    while (isspace(static_cast<unsigned char>(*body)))
        ++body;
    size_t length = strlen(body);
    while (length && isspace(static_cast<unsigned char>(body[length - 1])))
        --length;

    Reply reply{channel, index, generation, {}};
    if (!strcmp(channel.name, "#test") && length == 4 && !strncasecmp(body, "test", 4)) {
        if (sentTest && !Throttle::hasElapsed(lastTest, 10000))
            return;
        char coordinates[32] = {};
        if (!settings.location[0] && std::isfinite(latitude) && std::isfinite(longitude) &&
            latitude >= -90 && latitude <= 90 && longitude >= -180 && longitude <= 180 && (latitude || longitude))
            snprintf(coordinates, sizeof(coordinates), "%.6f, %.6f", latitude, longitude);
        const char *location = settings.location[0] ? settings.location : coordinates;
        snprintf(reply.text, sizeof(reply.text), "%s%s%s received your test.", nodeName[0] ? nodeName : "SenseCAP",
                 location[0] ? " " : "", location);
        if (xQueueSend(replies, &reply, 0) == pdTRUE) {
            sentTest = true;
            lastTest = millis();
        }
        return;
    }
    if (strcmp(channel.name, "#wx") || length != 8 || strncasecmp(body, "wx ", 3) ||
        strspn(body + 3, "0123456789") != 5 || weatherPending ||
        (requestedWeather && !Throttle::hasElapsed(lastWeather, 30000)))
        return;
    WeatherJob job{reply, {}};
    memcpy(job.zip, body + 3, 5);
    if (jobs && xQueueSend(jobs, &job, 0) == pdTRUE) {
        weatherPending = true;
        requestedWeather = true;
        lastWeather = millis();
    }
}

bool peek(Reply &reply)
{
    while (replies && xQueuePeek(replies, &reply, 0) == pdTRUE) {
        if (active && reply.generation == generation)
            return true;
        pop();
    }
    return false;
}

void pop()
{
    Reply reply;
    if (xQueueReceive(replies, &reply, 0) == pdTRUE && !strcmp(reply.channel.name, "#wx"))
        weatherPending = false;
}
} // namespace CairnChannelBots
