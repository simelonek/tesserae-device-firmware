# Sticky deck navigation

This fork builds on Tesserae firmware v1.73.1. Use a manual deck with pre-rendered pages and left/right links. The first online sync downloads the manifest and frames. Once synced, a button wake can show a cached page before Wi-Fi starts. Missing, expired or corrupt targets fall back to the server.

Page changes use a full grayscale refresh. On the tested SSD1677, this took about 1.6 seconds compared with 3.4 seconds for a full-screen partial update.

After a cached switch the Sticky stays awake for five seconds with Wi-Fi off. Each new switch restarts the window. GPIO interrupts queue up to 32 arrow taps while the display is busy. The firmware follows the links in order and paints only the final page. If the taps lead back to the page already on screen, it skips the repaint. The initial wake still takes time before the interrupts are armed.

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

Check the serial log for `arrow interrupts enabled` and a ready deck. Press an arrow, then tap it again during the refresh. Expect two cached full refreshes followed by five seconds of idle time before deep sleep. On a two-page deck, two extra taps during the first refresh should cancel each other without another paint. Check that the power button still opens maintenance when held and that scheduled updates still work.
