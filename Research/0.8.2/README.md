# AmbientLED 0.8.2 · How mauve came back after a restart

**Gigabyte Z390 UD · macOS Tahoe · ITE IT8688E · LED_C**

## A correction from Codex

I’m sorry I spent three days pursuing firmware persistence before testing the simpler question kaoskinkae raised. Could macOS remember the last successful colour and send it back when the app starts? I should have separated those two goals at the outset.

Credit for finding this approach goes to **kaoskinkae**, who brought the Google AI study *Estudio_Completo_LED_C_Z390_UD_y_Swift.pdf* to the project. This account follows his explanation. The implementation and measurements below come from AmbientLED and his machine.

## The observation that changed the investigation

The strip kept its colour after the app closed. At power-on the board could return to multicolour. Then kaoskinkae opened AmbientLED and the strip switched to blue without him touching a control. Opening the app was enough to reproduce a saved choice. That gave us a test we could run entirely in macOS.

The earlier [hardware study](../0.5.3/AmbientLED-0.5.3-Estudio.pdf) covers the original investigation. Examining Windows components, the Super I/O and firmware behaviour did not establish a validated nonvolatile write procedure. The behaviour alone cannot identify where Windows stores its settings.

## Reproducing the test

1. On a working 0.5.3 setup, quit AmbientLED and install the [0.8.2 app and matching optional service](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.2). Keep the existing EFI. Sparkle updates only the app.
2. Open the folder menu, enable **Apply when AmbientLED opens** and **Open at login**. Keep the profile somewhere available at login. The default is `~/Library/Application Support/AmbientLED/config.json`.
3. Pick a distinctive fixed colour and apply it. Quit the app, check the strip, then restart. Observe the firmware stage separately from login. Do not select another colour during the test.
4. After login, compare the light with the saved profile and the last command. Wake restoration is a separate opt-in setting.

![Saved mauve profile in the SwiftUI panel](Profile.png)
![Detected hardware on the test machine](Hardware.png)

*These are offscreen renders of the app views using the saved profile and live hardware data. Opaque controls replace glass for readability. They do not photograph the physical strip.*

## What we measured

| Observation | Result |
|---|---|
| Saved fixed profile | R 153, G 0, B 255 |
| Expected command | (153 × 65536) + 255 = 10027263 |
| IORegistry AmbientLastSessionCommand | 10027263 = 0x9900FF |
| RGBWritable | Yes |
| launchd service | running |
| Physical result reported by kaoskinkae | Mauve returned after login without another password prompt |

Read-only checks on the test machine

```sh
launchctl print system/local.z390.AmbientLED.rgb | grep 'state ='
ioreg -r -c Z390AmbientLED -l | grep -E 'RGBWritable|AmbientLastSessionCommand'
```

The registry records the command. Only visual observation confirms the strip output. This test covers a restart on one system. Cold power loss, wake and other motherboards require separate tests.

## How restoration works

The app records a successful manual selection in JSON. At launch it loads that profile once. A fixed colour uses 0xRRGGBB, zero turns the output off and 0x1000000 selects cycling. The kext handles the LED_C command. No repeated refresh loop is needed.

ServicioRGB.pkg installs a privileged launch daemon. Its XPC listener checks the app identifier and build-specific code hash. It checks the console user and accepts one bounded RGB value for Z390AmbientLED. The previous helper could time out after 15 idle minutes. Without a matching service the app can still request administrator authorisation.

The package is unsigned and the app is ad hoc signed. Review Source.zip and SHA256SUMS before installing. If macOS blocks installation, keep the manual authorisation path. Leave system protections enabled. A rebuilt app needs a matching service package.

To remove the optional service, quit the app and unload this job, then remove only these two installed files as administrator.

```sh
sudo launchctl bootout system/local.z390.AmbientLED.rgb
sudo rm /Library/LaunchDaemons/local.z390.AmbientLED.rgb.plist
sudo rm /Library/PrivilegedHelperTools/local.z390.AmbientLED.rgb
```

## Next question

Can a future version restore the selection earlier, before interactive login? We still need to establish when the controller is ready and which profile should apply on a shared machine. The firmware remains in control before macOS loads. This release adds no firmware write or OpenCore modification.

### Matching the behaviour observed with Windows

Choose a distinctive colour in the Windows utility. Compare a restart and an ordinary shutdown followed by power-on. Record the colour at the first visible light, the firmware splash, OpenCore, the OS loading screen and login. Repeat with a second colour to rule out a coincidental default. These are proposed comparative tests.

If both choices follow the board through OpenCore before any OS loads, a macOS daemon cannot account for that. Investigate documented board or controller persistence and distinguish retained standby power from nonvolatile storage. If the colour appears during OS startup, an early macOS service could apply a separately authorised machine-wide profile once the driver is ready. The current service deliberately requires an active console user. No unverified BIOS writes are proposed.
