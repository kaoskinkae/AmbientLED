# ServicioRGB 0.8.3 · AmbientLED 0.8.2 · Kext 0.5.3

The system LaunchDaemon uses RunAtLoad. It checks for Z390AmbientLED, protocol 2, RGBWritable and the matching board IDs for up to 30 seconds. A command already confirmed by the kext during this boot takes precedence. Otherwise it attempts one restore from a root-owned 0600 record in /private/var/db. A new successful request cancels pending startup retries.

After installation, requests use the same XPC code hash and active console checks as 0.8.2. The system record is shared across accounts. Opening the app can reapply that account’s JSON profile and replace the shared setting. The service does not read user files. Storage uses a temporary file, fsync and rename. The old manual helper cannot update this record directly.

## Rebuild and test on Intel macOS Tahoe

Use the paired app bundle in App/AmbientLED.app or rebuild with SPARKLE_DIR pointing at the Sparkle distribution and run sh App/build.sh. A rebuilt app needs its own matching package. Run sh package.sh from the source root. The resulting package is unsigned. The script runs input validation tests without installing the daemon. Driver sources are included for reference.

Run the simulation with `clang Sim.c -framework IOKit -framework CoreFoundation -o Sim && ./Sim`. It uses a snapshot of the boot logic with simulated IOKit and temporary storage. Check.c tests file handling and reads the real driver's last command. It expects a compatible machine with a confirmed command.

## Removal

Quit AmbientLED. To remove the daemon and saved machine-wide setting, run the following as an administrator. The application and personal profile remain installed.

```sh
sudo launchctl bootout system/local.z390.AmbientLED.rgb
sudo rm /Library/LaunchDaemons/local.z390.AmbientLED.rgb.plist
sudo rm /Library/PrivilegedHelperTools/local.z390.AmbientLED.rgb
sudo rm /private/var/db/local.z390.AmbientLED.rgb
```
