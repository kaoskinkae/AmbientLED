#!/bin/sh
set -eu
label=local.z390.AmbientLED.rgb
mkdir -p root/Library/LaunchDaemons root/Library/PrivilegedHelperTools scripts
bin=/Library/PrivilegedHelperTools/$label
plist=/Library/LaunchDaemons/$label.plist
hash=$(codesign -dvvvv App/AmbientLED.app 2>&1 | sed -n 's/^CDHash=//p')
test "${#hash}" = 40
codesign --verify --deep --strict -R="identifier \"local.z390.AmbientLED\" and cdhash H\"$hash\"" App/AmbientLED.app
clang -Wall -DHASH="\"$hash\"" RGB.c -framework IOKit -framework CoreFoundation -o root$bin
codesign -fs - root$bin
root$bin --test
cat > root$plist <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>Label</key><string>$label</string>
<key>ProgramArguments</key><array><string>$bin</string></array>
<key>RunAtLoad</key><true/>
<key>MachServices</key><dict><key>$label</key><true/></dict>
</dict></plist>
PLIST
plutil -lint root$plist
cat > scripts/postinstall <<SCRIPT
#!/bin/sh
set -eu
test "\$3" = / || exit 0
/bin/launchctl bootout system/$label 2>/dev/null || true
/bin/launchctl bootstrap system $plist
SCRIPT
chmod 755 scripts/postinstall
pkgbuild --root root --ownership recommended --identifier "$label" --version 0.8.3 --scripts scripts Entrega/ServicioRGB-0.8.3.pkg
