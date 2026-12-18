# Sticky deck navigation

This fork builds on Tesserae firmware v1.73.1. Use a manual deck with pre-rendered pages and left/right links. The first online sync downloads the manifest and frames. Once synced, a button wake can show a cached page before Wi-Fi starts. Missing, expired or corrupt targets fall back to the server.

On the SSD1677, the firmware remembers the last frame digest across deep sleep. It reads and verifies the previous frame before using the driver's fast grayscale waveform. Only changed pixels are driven. The tenth switch uses a full refresh to clear ghosting. An unknown starting image, a changed overlay or an SSD2677 also calls for a full refresh.

## Build and install

Use PlatformIO 6.1.19, as pinned in CI.

```sh
git submodule update --init --recursive
pio run -e seeed-reterminal-sticky
sh tools/test_deck.sh
```

The first install needs USB because an app-only OTA update leaves the original partition table in place. Back up the device first and verify the current layout against [partitions_sticky.csv](partitions_sticky.csv). The 7 MiB region from 0x870000 through 0xF6FFFF must be available. The first mount can format it. Cached pages remain on flash and may contain private information.

For a matching layout, use the separate files in `.pio/build/seeed-reterminal-sticky/`. Write bootloader.bin at 0x0, partitions.bin at 0x8000, ota_data_initial.bin at 0x10000 and firmware.bin at 0x20000. This selects the first OTA slot. Leave NVS at 0x9000 intact. Do not erase the whole chip. An automatic update from the server can replace this build.

## Check on hardware

After a successful sync, look for the deck version and page count in the serial log. Alternate the arrows ten times. Watch for cached page logs, nine fast updates and a full refresh. Compare small text and gray areas with the first image. Repeat after deep sleep and check that a scheduled refresh still brings in new data.
