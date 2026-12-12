#pragma once

#include <helpers/ChannelDetails.h>

namespace CairnChannelBots
{
constexpr size_t MAX_LOCATION_BYTES = 40;
struct Reply {
    ChannelDetails channel;
    uint8_t index;
    uint32_t generation;
    char text[104];
};

void begin();
bool enabled();
const char *location();
bool save(bool enabled, const char *location);
void receive(uint8_t index, const ChannelDetails &channel, const char *text, const char *nodeName,
             double latitude, double longitude);
bool peek(Reply &reply);
void pop();
} // namespace CairnChannelBots
