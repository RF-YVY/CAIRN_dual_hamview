# SenseCAP Indicator touchscreen guide

This guide covers the SenseCAP Indicator for Meshtastic running CAIRN Dual + HamView. The screenshots show MeshCore on a physical SenseCAP. The [project README](../README.md) covers compatible hardware, firmware installation, and the resident flash layout.

## Navigation and protocols

<img src="screens/sensecap/meshcore-home.png" width="360" alt="SenseCAP MeshCore dashboard with clock, signal graph, status cards, and shortcuts">

| Radio protocol | MeshCore settings | MeshCore tools |
| --- | --- | --- |
| <img src="screens/sensecap/meshcore-mode-selector.png" width="260" alt="Modes screen with the current protocol and switch button"> | <img src="screens/sensecap/meshcore-settings.png" width="260" alt="Settings tiles for LoRa, Network, GNSS, Hardware, Appearance, and Node"> | <img src="screens/sensecap/meshcore-tools.png" width="260" alt="Tools menu for announcements, observer, bots, spectrum, files, export, and connections"> |

- The home dashboard shows clock, power, chats, nodes, saved position, radio settings, network, and live RSSI. Use the side rail to open chats, nodes, spectrum, map, or settings. The home shortcuts open HamView, Files, and Tools.
- Use **Modes** to switch between Meshtastic and MeshCore. The SenseCAP restarts into the selected profile. Each profile keeps its own identity and data in internal flash.
- In Meshtastic, configure the radio region and channel settings on that profile. The home dashboard and HamView are available in both profiles. Use the Meshtastic companion app for complete channel and user settings.

## MeshCore operations

| Channel bots | Spectrum and waterfall | History export |
| --- | --- | --- |
| <img src="screens/sensecap/meshcore-channel-bots.png" width="260" alt="Channel bots settings with the public town and state field"> | <img src="screens/sensecap/meshcore-spectrum.png" width="260" alt="Receive-only spectrum chart and waterfall screen"> | <img src="screens/sensecap/meshcore-export.png" width="260" alt="Export history to SD card"> |

| Feature | Where to use it |
| --- | --- |
| Messages, channels, and quick replies | Open **Chats**. Pick a group or contact, compose a message or choose a quick reply, and view retained history. |
| Node discovery and repeater tools | Open **Nodes** to discover repeaters and look up routes or status. Select a repeater or room for its login tools. |
| Channel bots | Use **Tools → Channel bots** to turn on replies, set the optional public town and state, and save. Try `test` in `#test` and `wx 38652` in `#wx` from a separate radio. |
| Spectrum and waterfall | Use **Tools → Spectrum / waterfall** and start a 902–928 MHz receive-only sweep. Cyan shows the latest reading for each frequency and pink shows peak hold. Unsampled bins start at the chart floor. Stop the sweep or leave the screen to resume mesh reception and sending. |
| Saved position and map | Open **Settings → GNSS** to set the saved position. Open **Map** to view it and available node locations. Wi-Fi supplies uncached map tiles. Revisited tiles can be loaded from the SD cache. |
| Identity announcement | Use **Tools → Announce identity** to choose a nearby or repeated advert. Choose whether to include the saved position before sending it. |
| Observer and analyzer | Open **Tools → Observer / analyzer** and enter your broker and region settings. The observer uses Wi-Fi to upload observations while MeshCore is active. |
| Network and companion access | Open **Tools → Connections** to set Wi-Fi, manage Bluetooth, or enable TCP companion on a trusted LAN. |
| SD files and exports | Use **Files** to browse and edit supported SD files. Use **Tools → Export messages** to save the retained message snapshot as JSON Lines. |
| HamView | Open **HamView** from the home dashboard. Set Wi-Fi and your own HamAlert credentials to receive DX alerts. |
| Radio, clock, and display | Use **Settings → LoRa** for radio settings and scope. Tap the main clock for timezone and UTC/local options. Use **Settings → Appearance** for display options. |

## More screens

| Radio settings | Announce identity | Observer |
| --- | --- | --- |
| <img src="screens/sensecap/meshcore-radio.png" width="260" alt="MeshCore frequency, bandwidth and spreading factor controls"> | <img src="screens/sensecap/meshcore-announcement.png" width="260" alt="Announcement reach and saved location options"> | <img src="screens/sensecap/meshcore-observer.png" width="260" alt="Observer status and broker configuration"> |

| Connections | Files | HamView |
| --- | --- | --- |
| <img src="screens/sensecap/meshcore-connections.png" width="260" alt="Network setup with Wi-Fi and companion settings"> | <img src="screens/sensecap/meshcore-files.png" width="260" alt="SD file browser and new text file button"> | <img src="screens/sensecap/meshcore-hamview.png" width="260" alt="HamView DX spot list and Setup button"> |

The published captures hide live message contents, device names, coordinates, network details, and SD filenames.
