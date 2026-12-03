#!/bin/sh
# Installs Raumklang for the current user, without administrator rights:
#   app       -> ~/.local/share/raumklang, started via ~/.local/bin/raumklang
#   plugins   -> ~/.vst3 (where Linux DAWs look for VST3: Reaper, Bitwig, Ardour …)
#   menu      -> ~/.local/share/applications/raumklang.desktop
# Run it again to update, or with --remove to uninstall.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
APP="$HOME/.local/share/raumklang"
BIN="$HOME/.local/bin"
VST="$HOME/.vst3"
MENU="$HOME/.local/share/applications"

if [ "$1" = "--remove" ]; then
    rm -rf "$APP" "$BIN/raumklang" "$MENU/raumklang.desktop" "$VST/Raumklang Quelle.vst3" "$VST/Raumklang Return.vst3"
    echo "Raumklang ist entfernt."
    exit 0
fi

mkdir -p "$APP" "$BIN" "$VST" "$MENU"
cp "$HERE/Raumklang" "$APP/Raumklang"
cp "$HERE/icon.png" "$APP/icon.png"
chmod 755 "$APP/Raumklang"
ln -sf "$APP/Raumklang" "$BIN/raumklang"
for p in "$HERE"/Plugins/*.vst3; do
    [ -e "$p" ] || continue
    rm -rf "$VST/$(basename "$p")"
    cp -R "$p" "$VST/"
done
cat > "$MENU/raumklang.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Raumklang
Comment=Klang frei im Raum verteilen
Exec="$APP/Raumklang"
Icon=$APP/icon.png
Categories=AudioVideo;Audio;
Terminal=false
DESKTOP
command -v update-desktop-database >/dev/null 2>&1 && update-desktop-database "$MENU" >/dev/null 2>&1 || true
echo "Raumklang ist installiert: im Anwendungsmenü oder mit dem Befehl raumklang."
echo "Die Plugins liegen in $VST. DAW bitte neu starten."
case ":$PATH:" in
    *":$BIN:"*) ;;
    *) echo "Hinweis: $BIN steht nicht im PATH. Im Terminal startet Raumklang dann mit $APP/Raumklang." ;;
esac
