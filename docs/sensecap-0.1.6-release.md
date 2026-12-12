# SenseCAP Indicator 0.1.6 preview

- Added device-hosted MeshCore bots on `#test` and `#wx`. Keep the SenseCAP powered and in MeshCore mode. The test reply works offline, and weather uses the SenseCAP's own Wi-Fi.
- The test acknowledgement uses the radio's configured node name, followed by an optional town and state or the saved coordinates. Configure the public reply under **Tools → Channel bots**.
- Added the [SenseCAP touchscreen guide](sensecap-ui.md) with on-device screenshots and operating steps.

## Install or update

- For a fresh installation, use the 8 MB factory image or the web flasher after backing up device data.
- For a compatible resident installation, the [MeshCore-only update](../README.md#update-meshcore-on-an-existing-resident-installation) writes the MeshCore slot at `0x3F0000`.
- Use `SHA256SUMS.txt` to verify downloads. The RP2040 v2.1 UF2 is the separate SD-bridge image.

The new MeshCore application was written to the operator's SenseCAP and verified. The firmware booted with channel replies enabled and the town and state field available. The published package was checked offline against the resident layout, verified clean filesystems, and erased settings region. The complete factory image has yet to be exercised on a second blank unit.

During screenshot capture, the map service failed to start on the operator unit, and the numeric spectrum status line displayed an incorrect value during a sweep. These observations are open issues for this preview.
