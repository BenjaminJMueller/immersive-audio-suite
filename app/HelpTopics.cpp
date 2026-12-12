#include "HelpOverlay.h"

namespace rkapp {

std::vector<HelpTopic> helpTopics() {
    using rkui::tr;
    return {
        {tr("Überblick"),
         tr("Raumklang verteilt Quellen auf ein Lautsprecher-Layout oder binaural auf Kopfhörer. Die vier Schritte oben führen durch den Aufbau.\n"
             "# Lautsprecher\n"
             "Layout wählen, Lautsprecher platzieren und einmessen.\n"
             "# Quellen\n"
             "Eingänge, Testklänge und DAW-Spuren im Raum platzieren.\n"
             "# Raum\n"
             "Den Hall für alle Quellen einstellen.\n"
             "# Ausgabe\n"
             "Audiogerät, Routing, Kopfhörer, Kompressor und Limiter.\n"
             "# Erklärungen\n"
             "Hinter jedem (i) steht eine kurze Erklärung zur jeweiligen Einstellung.")},
        {tr("Lautsprecher"),
         tr("# Layout\n"
             "Eine Vorlage wählen und die Lautsprecher in der Ansicht ziehen. Abstand und Azimut gelten vom Hörplatz aus: 0° ist vorne, positive Winkel liegen links.\n"
             "# Panning\n"
             "VBAP für Lautsprecher rund um den Hörplatz, DBAP für Aufbauten ohne Mitte, Ambisonics für gleichmäßige Kuppeln. „Automatisch“ wählt passend zum Layout.\n"
             "# Subwoofer\n"
             "Ein Lautsprecher lässt sich als Subwoofer markieren. Er erhält einen Tiefpass bei der Trennfrequenz (Linkwitz-Riley 4. Ordnung). Jede Quelle speist ihn über ihren Sub-Send. Bassmanagement gibt den Hauptlautsprechern den passenden Hochpass.\n"
             "# Stumm und Solo\n"
             "M und S in der Liste schalten einzelne Lautsprecher stumm oder solo.")},
        {tr("Einmessen"),
         tr("# Mit Mikrofon\n"
             "Ein Messmikrofon mit Kugelcharakteristik steht auf Ohrhöhe, jeder Lautsprecher spielt einen Sweep. Der Modus „Schnell“ gleicht mit einem Messpunkt Laufzeit und Pegel aus. „Mit Positionen“ misst mit mehreren Messpunkten auch die Positionen. Positionen gelten erst, wenn mindestens vier Messpunkte sie bestätigen.\n"
             "# Mit dem iPhone\n"
             "Die App „Raumklang Messen“ erfasst mit dem LiDAR-Sensor Position und Ausrichtung jedes Lautsprechers. Die Datei auf das Raumklang-Fenster ziehen. Laufzeit und Pegel misst das iPhone nicht, dafür danach mit Mikrofon im Modus „Schnell“ messen.\n"
             "# Ohne Messung\n"
             "„Laufzeit und Pegel ausgleichen“ rechnet beides aus dem Layout. Das setzt genaue Positionen voraus.")},
        {tr("Quellen"),
         tr("# Arten\n"
             "Eine Quelle ist ein Eingang des Audio-Interfaces, ein Testklang oder eine DAW-Spur über das Plugin „Raumklang Quelle“.\n"
             "# Position und Regler\n"
             "Quellen in der Ansicht ziehen. Ein Doppelklick auf einen Regler setzt ihn zurück, ein Doppelklick auf den Wert erlaubt die Eingabe.\n"
             "# Klang\n"
             "Pegel, Breite, Hall-Send und Sub-Send je Quelle. Abstrahlung: Bei 100 % ist der Direktschall nach hinten 12 dB leiser und dumpfer. Doppler verzögert die Quelle um die Schalllaufzeit ihres Abstands (2,9 ms pro Meter), bei Bewegung ändert sich die Tonhöhe.\n"
             "# Bewegung\n"
             "Kreisbahn, Acht, Pendel, Spirale, Auf und ab oder Zufällig. Jedes Muster beginnt an der aktuellen Position.")},
        {tr("Raum"),
         tr("Der Hall kommt aus allen Lautsprechern, auf jedem dekorreliert. Wie viel jede Quelle abgibt, regelt ihr Hall-Send.\n"
             "# Nachhallzeit\n"
             "Zeit, in der der Hall um 60 dB abklingt, getrennt für Tiefen (100 Hz), Mitten (1 kHz) und Höhen (8 kHz). Die Punkte lassen sich in der Kurve ziehen.\n"
             "# Anteile\n"
             "Frühe Reflexionen sind die ersten Reflexionen von Wänden und Decke, der Cluster die dichten Reflexionen danach, der Nachhall das Ausklingen. „Gesamt“ regelt alle drei gemeinsam.\n"
             "# Raumgröße und Pre-Delay\n"
             "Die Raumgröße ist der Abstand der Wände. Das Pre-Delay ist die Zeit zwischen Direktschall und ersten Reflexionen.")},
        {tr("Ausgabe"),
         tr("# Audiogerät\n"
             "Raumklang spielt direkt auf das Audio-Interface, ohne virtuelle Audiogeräte. Unter Windows stehen ASIO und Windows Audio (WASAPI) zur Wahl.\n"
             "# Routing\n"
             "Standard: Lautsprecher 1 auf Ausgang 1 und so weiter. Mehrere Lautsprecher auf einem Ausgang werden summiert.\n"
             "# Kopfhörer\n"
             "„Kopfhörer, Anlage“ bildet die eingerichteten Lautsprecher binaural nach. „Kopfhörer, frei“ rechnet die Quellen direkt binaural. Als HRTF stehen ein Kopfmodell, die Kunstköpfe KU 100 und KEMAR sowie eigene SOFA-Dateien zur Wahl. Eine SOFA-Datei lässt sich auch auf das Fenster ziehen.\n"
             "# Kompressor und Limiter\n"
             "Der Kompressor regelt alle Lautsprecher gemeinsam, die räumliche Abbildung bleibt erhalten. Der Limiter ist die letzte Stufe vor jedem Ausgang, kein Sample überschreitet das Ceiling.")},
        {tr("Szenen"),
         tr("Eine Szene speichert den Mix: Position, Pegel, Breite und Hall-Send jeder Quelle, die Positionen der DAW-Spuren und den Raum.\n"
             "# Anlegen und abrufen\n"
             "„+ Neue Szene“ legt den aktuellen Mix als Szene an. Ein Klick auf eine Szene blendet in der eingestellten Überblendzeit dorthin, die Pfeile gehen zur vorigen und nächsten Szene.\n"
             "# Ändern\n"
             "„Aktualisieren“ überschreibt die aktive Szene. Rechtsklick auf eine Szene: Umbenennen, Überblendzeit, Löschen.")},
        {tr("DAW-Plugins"),
         tr("# Raumklang Quelle\n"
             "Ein Plugin pro Spur. Steht sein Ziel auf „Automatisch“ oder „An die App“, spielt die App die Spur über ihr Audiogerät, die Spur in der DAW bleibt still. Bis zu 32 Spuren gleichzeitig.\n"
             "# Raumklang Return\n"
             "Bringt die Lautsprechersignale der App zurück in die DAW, etwa für einen Bounce.\n"
             "# Abtastrate\n"
             "DAW und App müssen mit derselben Abtastrate laufen.\n"
             "# Automation\n"
             "Position und Klang einer DAW-Spur lassen sich in der App oder im Plugin einstellen. Liest die DAW Automation, gilt die Automation.")},
    };
}

} // namespace rkapp
