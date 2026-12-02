# Raumklang

Sprache: Deutsch, [English](README.en.md)

Raumklang ist ein freies Werkzeug für räumlichen Klang auf macOS und Windows. Es verteilt Klangquellen frei im Raum auf beliebig viele Lautsprecher, vom Stereopaar über Ring, Kuppel und 7.1.4 bis zum *Donut*, bei dem sich zwei Lautsprecherringe gegenüberstehen. Dazu gibt es Hall, Kopfhörer-Wiedergabe (binaural, auch mit gemessenen HRTFs aus SOFA-Dateien) und zwei Plugins für die DAW. Ein Audio-Interface genügt: Die App spricht es direkt an, zusätzliche Programme für das Routing sind nicht nötig.

![Lautsprecher](docs/screenshots/01-lautsprecher.png)

> Raumklang ist eine frühe Version (0.1) und [mit KI entwickelt](#mit-ki-entwickelt). Im Einsatz erprobt ist es mit zwölf Lautsprechern im Ring. Fehler und Lücken sind möglich, siehe [Funktionsumfang und Grenzen](#funktionsumfang-und-grenzen). Wenn es jemandem bei einem eigenen Projekt weiterhilft, freue ich mich.

Herunterladen: [neueste Version für macOS (.dmg) und Windows (.zip)](https://github.com/BenjaminJMueller/immersive-audio-suite/releases/latest), dazu die [Hinweise zur Installation](#installation).

## Hintergrund

Raumklang ist im Rahmen der Lehre entstanden. In Seminaren und Installationen wird mit Mehrkanal-Aufbauten gearbeitet, die sich von Projekt zu Projekt ändern: ein Ring im Seminarraum, eine Kuppel, Lautsprecher um eine Mittelsäule herum. Studierende sollen damit Klang im Raum gestalten, meist ohne Vorerfahrung in Mehrkanal-Technik und auf ihren eigenen Rechnern.

Eine Besonderheit ist der *Donut*: zwei Lautsprecherringe, die sich gegenüberstehen, ein innerer nach außen und ein äußerer nach innen gerichtet, das Publikum dazwischen. Ein solcher Aufbau hat keinen zentralen Hörplatz, gängige Verfahren wie VBAP gehen aber genau davon aus.

## Ziele

In der Lehre stellten sich vor allem zwei Hürden.

Die erste ist das Routing über Zusatzprogramme. Schickt die DAW ihren Ton über ein virtuelles Audiogerät an ein zweites Programm, kommt eine ganze Kette dazu: unter macOS etwa ein Loopback-Treiber, oft zusammen mit einem Gerät mit mehreren Ausgängen oder einem Aggregatgerät in *Audio-MIDI-Setup*, unter Windows zusätzlich ein Audio-Server oder ein Treiber-Wrapper, weil ein ASIO-Treiber nur von einem Programm zur Zeit geöffnet werden kann. Jedes dieser Glieder ist auf jedem Rechner neu einzurichten, und klingt es am Ende nicht, ist schwer herauszufinden, an welcher Stelle der Kette es hängt.

Die zweite ist die Bedienung. In Seminaren arbeiten Studierende auf ihren eigenen Rechnern, mit macOS und Windows, und meist ohne Vorerfahrung in Mehrkanal-Technik. Eine Sitzung soll mit Klang im Raum beginnen, nicht mit der Einrichtung von Treibern. Lautsprecher-Setup, Quellen und Verfahren sollen an einem Ort liegen, mit einer Rückmeldung, ob ein Aufbau passt.

Daraus ergaben sich die Anforderungen an dieses Werkzeug:

- stabil: kein Absturz im Betrieb, auch nicht bei unsinnigen Eingaben, fehlerhaften Plugins oder Gerätewechseln, mit automatischen Tests auf allen Systemen
- keine Zusatzprogramme: die App spricht das Audio-Interface direkt an, die Plugins arbeiten in der DAW
- flexible Lautsprecher-Aufbauten bis zum Donut, mit einer verständlichen Rückmeldung, ob das Layout passt
- Hall und Kopfhörer-Wiedergabe an einem Ort, damit auch ohne Lautsprecher gearbeitet werden kann
- lauffähig auf einem normalen Rechner unter macOS und Windows, verständlich auch für Studierende ohne Vorerfahrung
- frei und quelloffen, ohne Lizenzkosten

## Arbeitsablauf

Die App führt in vier Schritten von den Lautsprechern bis zur Ausgabe.

### 1 Lautsprecher

Eine Vorlage wählen (Stereo, Quadrofonie, 5.1, 7.1.4, Ring, Kuppel, Würfel, Donut) oder Lautsprecher frei setzen und ziehen. Für jeden Lautsprecher lassen sich Name, Ausgang am Audio-Interface, Position, Ausrichtung und Pegel einstellen. M und S in der Seitenleiste schalten einzelne Lautsprecher stumm oder solo, zum Abhören einzelner Lautsprecher. Das Panning bleibt dabei unverändert. In der Seitenleiste wird jeder Lautsprecher über ⋯ oder Rechtsklick umbenannt, dupliziert, als Subwoofer markiert, abgeschaltet oder entfernt, *+ Lautsprecher hinzufügen* setzt einen weiteren auf den Kreis. Die 3D-Ansicht zeigt jeden Lautsprecher als Box, die in ihre Abstrahlrichtung zeigt. Raumklang prüft das Layout und sagt in Klartext, ob es passt und welches Verfahren es nimmt. *Laufzeit und Pegel ausgleichen* gleicht Laufzeit und Pegel an, wenn Lautsprecher unterschiedlich weit weg stehen.

### 2 Quellen

Jede Quelle ist ein Eingang des Audio-Interfaces, eine Spur aus der DAW oder ein eingebautes Testsignal (rosa Rauschen, Sinuston, Klicks). Quellen werden in der Draufsicht gezogen oder über Azimut, Elevation und Abstand gesetzt, dazu Pegel, Breite, Hall-Send, Sub-Send und Distanzeffekt. Unter *Bewegung* läuft eine Quelle auf Wunsch von selbst: Kreisbahn, Acht, Pendel, Spirale, Auf und ab oder Zufällig, mit einstellbarem Tempo. Jedes Muster beginnt an der aktuellen Position. Jede Quelle hat in der Seitenleiste M (stumm) und S (solo).

### 3 Raum

Hall mit Raumtypen (Studio, Kammer, Saal, Kirche, Platte), wählbar links in der Liste oder rechts unter *Raumtyp*. Die Nachhallzeit lässt sich getrennt für Tiefen, Mitten und Höhen direkt in der Kurve ziehen, dazu Raumgröße, Pre-Delay und die Anteile von frühen Reflexionen, Cluster und Nachhall. Der Zeitverlauf darunter zeigt, wie der Hall nach dem Direktschall aufgebaut ist.

### 4 Ausgabe

Audiogerät, Abtastrate und Puffer, Master-Pegel, *Lautsprecher einzeln anspielen* zum Prüfen der Verkabelung und das Routing der Lautsprecher auf die Ausgänge. Vor dem Limiter liegt ein 3D-Kompressor: Er regelt alle Lautsprecher gemeinsam, damit die räumliche Abbildung erhalten bleibt. Wird das Audio-Interface ab- und wieder angesteckt, öffnet die App es von selbst neu.

Unter *Hören über* stehen drei Wege. *Lautsprecher* gibt jedem Lautsprecher seinen Ausgang am Audio-Interface. *Kopfhörer, Anlage* rechnet die eingerichteten Lautsprecher binaural in den Kopfhörer, jeden aus seiner Richtung, etwa um einen Mix für die Anlage ohne Lautsprecher vorzubereiten. *Kopfhörer, frei* rechnet die Quellen direkt binaural um den Kopf, unabhängig vom Layout. Für beide Kopfhörer-Wege lässt sich unter *HRTF* das eingebaute Kopfmodell oder eine SOFA-Datei mit gemessenen Kopfübertragungsfunktionen wählen.

Unter der Raumansicht liegt die Leiste *Szenen*: Sie speichert den ganzen Mix und ruft ihn mit Überblendzeit wieder ab, mit Pfeilen für die vorherige und nächste Szene. Unten in der Seitenleiste steht fest der Master mit Master-Pegel, Pegelanzeige und Gain Reduction.

<p>
  <img src="docs/screenshots/02-quellen.png" width="49%" alt="Quellen">
  <img src="docs/screenshots/03-raum.png" width="49%" alt="Raum">
</p>

Projekte werden automatisch gesichert, alle Schritte lassen sich rückgängig machen (⌘Z / Strg+Z). Beim ersten Start erklärt eine kurze Einführung die vier Bereiche und bietet an, mit einer Demo oder dem eigenen Aufbau zu beginnen; unter *Hilfe* (?) lässt sie sich wieder aufrufen. Jede Überschrift mit (i) öffnet beim Klick eine Erklärung. Hat das Audiogerät weniger Ausgänge als das Layout Lautsprecher, schaltet die Demo von selbst die Kopfhörer-Wiedergabe ein. Die Oberfläche ist auf Deutsch, Englisch lässt sich unter *Hilfe* (?) umstellen.

## Lautsprecher einmessen

Wo die Lautsprecher wirklich hängen, lässt sich auf zwei Wegen messen. Beide enden in einer Vorschau: gestrichelt die bisherige Position, ausgefüllt die gemessene. *Übernehmen* schreibt sie ins Layout, und *Rückgängig* nimmt das wieder zurück.

### Mit Mikrofon

Im Schritt *Lautsprecher* rechts unter *Einmessen* startet *Mit Mikrofon einmessen*. Ein Messmikrofon steht auf Ohrhöhe, jeder Lautsprecher spielt nacheinander einen kurzen Gleitton. Aus der Laufzeit folgt der Abstand, aus dem Pegel die Lautstärke. Es gibt zwei Arten:

- *Schnell*: ein Messpunkt. Laufzeit und Pegel werden dort angeglichen.
- *Mit Positionen*: 4 bis 12 Messpunkte (Standard 8), abwechselnd auf Ohrhöhe und 50 cm höher. Raumklang berechnet daraus die Position jedes Lautsprechers (Multilateration) und rechnet die Verzögerung des Audio-Interfaces von selbst heraus. Beim Donut sieht nicht jeder Punkt jeden Lautsprecher, deshalb beginnt die Messung dort mit 8 Punkten.

Raumklang zeigt, wo das Mikrofon als Nächstes hin muss. Ein fehlendes Mikrofon, ein stummer Lautsprecher oder ein übersteuerter Eingang ergeben eine Meldung in Klartext statt eines falschen Ergebnisses. Vertauschte Kabel erkennt die Messung ebenfalls („Vertauscht mit A3?“).

<p>
  <img src="docs/screenshots/04-einmessen.png" width="49%" alt="Messpunkte">
  <img src="docs/screenshots/05-einmessen-ergebnis.png" width="49%" alt="Ergebnis der Messung">
</p>

### Mit dem iPhone

Die App *Raumklang Messen* läuft auf einem iPhone oder iPad mit LiDAR. Zuerst den Hörplatz antippen, dann die Richtung „vorne“, dann jeden Lautsprecher. Die App misst Position und Ausrichtung jedes Lautsprechers. Die Datei kommt per AirDrop, Mail oder Cloud auf den Rechner. In Raumklang lädt sie *iPhone-Messung laden*, oder sie wird einfach auf das Fenster gezogen.

Eine Web-App kann das nicht: Safari auf dem iPhone bietet kein WebXR, eine Webseite kommt also weder an LiDAR noch an die Raumerfassung von ARKit. Deshalb ist *Raumklang Messen* eine kleine native App (`ios/RaumklangMessen`). Zum Installieren mit Xcode und einer kostenlosen Apple-ID auf das eigene Gerät spielen, siehe [ios/README.md](ios/README.md).

Am besten beide Wege zusammen: das iPhone für Position und Ausrichtung, danach das Mikrofon im Modus *Schnell* für Laufzeit und Pegel.

## In der DAW

Es gibt zwei Plugins, als VST3 und auf dem Mac zusätzlich als AU für Logic Pro.

*Raumklang Quelle* kommt auf jede Spur. Läuft die Raumklang-App, erscheint die Spur dort unter *Aus der DAW*, und die App spielt sie über ihr Audio-Interface, ganz ohne Routing. Position, Breite, Pegel, Hall-Send, Sub-Send, Stumm und Solo sind in der DAW automatisierbar, und was in der App an der Spur geändert wird, nimmt die DAW als Automation auf. Das Plugin zeigt den Raum von oben, von vorne oder in 3D, mit den anderen Spuren blass im Hintergrund. Ohne App gibt das Plugin einen Kanal pro Lautsprecher aus; die Spur braucht dann so viele Kanäle wie das Layout Lautsprecher.

Die Stumm- und Solo-Tasten der DAW selbst erreichen ein Plugin nicht, weder als AU noch als VST3, und weil der Ton die Spur vor dem Kanalzug verlässt, würden sie auf die App nicht wirken. Eine Bedienoberfläche bekommt diese Tasten aber von jeder gängigen DAW gemeldet. Die App meldet sich deshalb als Mackie Control mit drei Erweiterungen (XT) an, zusammen 32 Kanäle, über die virtuellen MIDI-Ports *Raumklang 1* bis *Raumklang 4*. Sie liest daraus die Kanalnamen und die Stumm- und Solo-LEDs und ordnet sie über den Namen den Spuren mit *Raumklang Quelle* zu. Fader und Tasten der DAW bleiben dabei unberührt, die App sendet nur die Antworten auf die Erkennung.

Einrichten in Logic Pro, einmalig: Raumklang starten, dann in Logic *Logic Pro → Bedienoberflächen → Einrichten…* öffnen, *Neu → Installieren…* wählen, *Mackie Control* hinzufügen und im Inspektor links Ausgangs- und Eingangsport auf *Raumklang 1* stellen. Für mehr als acht Spuren ebenso *Mackie Control XT* hinzufügen, mit den Ports *Raumklang 2*, *Raumklang 3* und *Raumklang 4*. Logic speichert die Einrichtung für alle Projekte. Die App muss laufen, bevor Logic startet, sonst findet Logic die Ports nicht; dann Logic neu starten. Die App erkennt die Spuren am Namen. Trägt das Plugin einen eigenen Namen, muss er mit dem Spurnamen in Logic übereinstimmen oder ihn aufgreifen. Haben zwei Spuren denselben Namen, folgt die App ihnen nur, solange beide gleich geschaltet sind. Andere DAWs mit Mackie-Control-Unterstützung (Cubase, Nuendo, Reaper, Studio One, Ableton Live) lassen sich auf demselben Weg einrichten. Unter Windows gibt es keine virtuellen MIDI-Ports, dort bleibt es bei den Tasten im Plugin.

Zusätzlich hat *Raumklang Quelle* oben im Fenster eigene Tasten M und S. Sie gelten für die Spur in der App, lassen sich wie jeder andere Parameter automatisieren und wirken zusammen mit denen der DAW: Die Spur ist stumm, wenn eine der beiden Seiten sie stumm schaltet.

*Raumklang Return* (der Rückweg) holt die Lautsprechersignale der App zurück in die DAW, zum Aufnehmen und für Bounces in Echtzeit. In Logic etwa auf einem Aux in 7.1.4 für zwölf Lautsprecher; bei mehr Lautsprechern übernehmen weitere Spuren den Rest.

DAW und App müssen mit derselben Abtastrate laufen. Die Plugins sagen es, wenn nicht.

Das Lautsprecher-Setup teilen sich App und Plugins über eine Datei im Benutzerordner (`Raumklang/Lautsprecher-Setup.json`). Ein in der App eingerichtetes Layout steht damit sofort in der DAW bereit, und alle Quellen-Plugins einer Sitzung verwenden immer denselben Raum. Das DAW-Projekt speichert das Layout mit.

## Technischer Ansatz

### Verfahren

Drei Panning-Verfahren mit automatischer Auswahl:

- *VBAP* (Pulkki 1997) für Layouts, die den Hörplatz umschließen. 2D oder 3D wird selbst erkannt. Für unvollständige Kuppeln werden virtuelle Lautsprecher ergänzt, deren Anteil auf die Nachbarn verteilt wird. Breite über MDAP.
- *DBAP* (Lossius 2009) für Layouts ohne zentralen Hörplatz, erweitert um die Ausrichtung der Lautsprecher. Ein Lautsprecher, der von der Quelle wegzeigt, trägt weniger bei. Damit funktioniert der Donut: Innenring nach außen, Außenring nach innen, das Publikum dazwischen.
- *Ambisonics* bis 3. Ordnung (ACN/SN3D) mit AllRAD-Decoder und max-rE-Gewichtung.

Wird ein Lautsprecher während der Wiedergabe verschoben, gleiten Pegel, Laufzeit und Panning auf die neuen Werte, ohne Blende und ohne die Verzögerungsleitungen zu leeren. Nur wenn sich der Aufbau selbst ändert (Zahl der Lautsprecher, Verfahren), blendet die Engine kurz um.

### Hall

Frühe Reflexionen (8 Abgriffe) und ein dichter Reflexions-Cluster (16 Abgriffe), danach ein Feedback Delay Network mit 16 Leitungen, Hadamard-Rückkopplung, Eingangsdiffusion und frequenzabhängiger Dämpfung (getrennte Nachhallzeit unterhalb von 250 Hz). Jede Rückkopplungsschleife hat einen eigenen Allpass, und die Leitungen werden langsam moduliert, damit die Fahne früh dicht ist und auch bei leisen Signalanteilen nicht flattert. Jeder Lautsprecher bekommt eine eigene, dekorrelierte Mischung.

### Kopfhörer

Zwei Wege stehen zur Wahl. Das eingebaute Kopfmodell ist das Strukturmodell nach Brown und Duda: interauraler Laufzeitunterschied, Kopfschatten und Ohrmuschel-Echos, die von Richtung und Höhe abhängen, dazu eine sanfte Höhenabsenkung von hinten. Es braucht keine Messdaten.

Mit einer SOFA-Datei (AES69, Konvention SimpleFreeFieldHRIR) rechnet Raumklang mit gemessenen Kopfübertragungsfunktionen, etwa eines Kunstkopfs oder des eigenen Kopfes. Jeder Lautsprecher, real oder virtuell, wird mit der Impulsantwort der nächstgelegenen gemessenen Richtung für beide Ohren gefaltet. Die Faltung arbeitet blockweise im Frequenzbereich (gleichmäßig partitioniert, Overlap-Save) und verzögert den Kopfhörer um 64 Samples. Andere Abtastraten der Datei werden beim Laden umgerechnet. Die Datei liest [libmysofa](https://github.com/hoene/libmysofa).

Im Modus *Kopfhörer, frei* laufen die Quellen über 19 virtuelle Richtungen um den Kopf.

### Abstrahlverhalten und Doppler-Effekt

Jede Quelle hat eine Richtwirkung und eine Ausrichtung. Zeigt sie vom Hörplatz weg, wird der Direktschall leiser (bis 12 dB) und dumpfer, der Hall-Send bleibt gleich. Der Doppler-Effekt ist je Quelle zuschaltbar: Die Quelle wird um die Schalllaufzeit ihres Abstands verzögert, sodass sich bei Bewegung die Tonhöhe ändert, höchstens um 10 %.

### Ausgangsstufe

Vor dem Limiter liegt ein 3D-Kompressor. Er misst den lautesten Ausgang und senkt alle Lautsprecher um denselben Betrag ab, so bleibt die räumliche Abbildung stehen. Danach begrenzt ein Limiter jeden Ausgang auf die eingestellte Ceiling.

### Subwoofer und Bassmanagement

Ein Lautsprecher wird in der Seitenleiste als Subwoofer markiert. Jede Quelle speist ihn über ihren Sub-Send, in der App wie im Plugin. Standard ist −∞, eine Quelle geht also erst auf den Subwoofer, wenn ihr Sub-Send aufgezogen wird. Das Panning hat darauf keinen Einfluss: Wo eine Quelle steht und wie weit weg, ändert am Subwoofer nichts, nur Pegel, Stumm, Solo und eben der Sub-Send. Der Subwoofer bekommt einen Tiefpass an der Trennfrequenz (40 bis 200 Hz, Standard 80 Hz, Linkwitz-Riley 4. Ordnung). Ohne Bassmanagement (Standard) laufen die Hauptlautsprecher im Vollbereich und der Subwoofer ergänzt sie. Eingeschaltet bekommen die Hauptlautsprecher den passenden Hochpass, dann kommt der Bass nur aus dem Subwoofer. Trennfrequenz und Sub-Pegel stehen im Schritt Ausgabe. Ohne Subwoofer im Aufbau ändert sich nichts.

### Visualisierung

Zwischen jeder klingenden Quelle und ihren Lautsprechern leuchten kleine Schallteilchen. Ihre Dichte zeigt, wie viel Energie jeder Lautsprecher von der Quelle bekommt, abhängig von Verstärkung und Pegel. Der Hall erscheint in eigener Farbe als weicher Schleier, der von den Quellen zu den Lautsprechern zieht.

### Stabilität

Der Audio-Thread reserviert keinen Speicher, sperrt nichts und wartet auf nichts. Layoutwechsel werden außerhalb des Audio-Threads vorbereitet und ohne Unterbrechung übernommen. Alle Eingaben (auch NaN und Unendlich aus fehlerhaften Plugins) werden abgefangen. Projektdateien werden atomar geschrieben und beim Laden vollständig geprüft. SOFA-Dateien werden außerhalb des Audio-Threads geladen und geprüft; eine unbrauchbare Datei ergibt eine Meldung, bis dahin spielt das Kopfmodell.

### Tests

Bei jedem Pull Request und jedem Stand auf `main` laufen in der CI:

- Unit-Tests für Geometrie, alle Panning-Verfahren, Hall, Kopfhörer-Wiedergabe (Kopfmodell und Faltung mit gemessenen HRTFs) und Engine
- ein Test, der beweist, dass der Audio-Thread nie Speicher reserviert oder freigibt
- Stresstests mit gleichzeitigem Audio- und Bedien-Thread, zufälligen Layouts, Blockgrößen, Abtastraten und unsinnigen Werten
- dieselben Tests unter AddressSanitizer, UndefinedBehaviorSanitizer und ThreadSanitizer
- 5 Minuten Fuzzing der Engine mit libFuzzer
- Tests der Projektdatei und von SOFA-Dateien mit beschädigten und manipulierten Daten
- ein Host-Stresstest beider Plugins (Kanalzahlen, Automation aus einem zweiten Thread, beschädigte Zustände, Editoren)
- [pluginval](https://github.com/Tracktion/pluginval) mit Strenge 10 auf macOS, Windows und Linux

Dazu kommen Hörtests an echten Aufbauten, zuletzt mit zwölf Lautsprechern im Ring.

## Funktionsumfang und Grenzen

| | |
|---|---|
| Lautsprecher | bis 128 in der App, bis 64 je Plugin-Spur, frei platzierbar, Ausrichtung, Pegel, Verzögerung, Ausgang, Subwoofer mit Bassmanagement (Crossover 40 bis 200 Hz) |
| Vorlagen | Stereo, Quadrofonie, 5.1, 7.1.4, Ring (2 bis 64), Kuppel, Würfel, Donut (Innen-/Außenring frei) |
| Quellen | bis 64 in der App, Eingänge des Audio-Interfaces, DAW-Spuren oder Testsignale, mono oder stereo im Plugin |
| Verfahren | VBAP (2D/3D), DBAP mit Richtwirkung, Ambisonics 3. Ordnung |
| Hall | ein gemeinsamer Raum, FDN, Vorlagen und Regler |
| Kopfhörer | Strukturmodell oder gemessene HRTFs aus SOFA-Dateien |
| Ausgabe | direkt auf das Audiogerät (Core Audio, WASAPI, ASIO mit allen Kanälen des Interfaces), Routing, Bassmanagement, Sub-Send je Quelle, 3D-Kompressor, Limiter, Lautsprechertest |
| Sprachen | Deutsch (Standard), Englisch |
| Systeme | macOS 11 oder neuer (Apple Silicon und Intel), Windows 10/11 64 Bit, Linux |

Bekannte Grenzen:

- Ohne laufende App rechnen die Plugins in der DAW. DAWs ohne Mehrkanal-Spuren (z. B. Ableton Live, Logic außerhalb von Surround) können die Lautsprecherkanäle dann nicht weiterreichen. Mit laufender App spielt die App die Spuren direkt, das geht in jeder DAW.
- Stumm und Solo der DAW erreichen die App nur über die Einrichtung als Mackie Control (siehe [In der DAW](#in-der-daw)), mit bis zu 32 Kanälen der DAW, also den ersten 32 Spuren im Mixer. Unter Windows gelten nur die Tasten im Plugin.
- Die gemessenen HRTFs werden ohne Interpolation verwendet: Jeder Lautsprecher bekommt die nächstgelegene gemessene Richtung. Head-Tracking gibt es nicht.
- Keine OSC-Fernsteuerung, keine Ambisonics-Eingänge, keine Entzerrung (EQ) beim Einmessen (siehe Roadmap).
- Das Einmessen mit Mikrofon misst Position, Laufzeit und Pegel, nicht die Ausrichtung. Die Genauigkeit hängt von Zahl und Abstand der Messpunkte ab. In der Simulation eines Rings mit 3 m Radius liegen 8 Messpunkte im Mittel 4 cm daneben, höchstens etwa 15 cm, mit 5 Punkten etwa doppelt so viel. Ein gemessener Abstand (Zollstock, Laser) macht es genauer. Raumklang zeigt die Genauigkeit je Lautsprecher an. Die iPhone-App ist noch nicht auf einem echten Gerät erprobt.
- Mac-App und Plugins sind nicht von Apple beglaubigt. Beim ersten Start *Systemeinstellungen → Datenschutz & Sicherheit → Dennoch öffnen*, oder im Terminal `xattr -dr com.apple.quarantine "/Applications/Raumklang.app"`. Unter Windows bei SmartScreen *Weitere Informationen → Trotzdem ausführen*.

## Installation

Auf macOS (ab 11, Apple Silicon und Intel) `Raumklang-<Version>-mac.dmg` öffnen und *Raumklang.app* in *Programme* ziehen. Beim ersten Start installiert die App die Plugins selbst (AU für Logic und GarageBand, VST3, in den Benutzerordner), neu installieren geht über *Hilfe → Plugins installieren*. Die App ist noch nicht von Apple beglaubigt: Beim ersten Start *Systemeinstellungen → Datenschutz & Sicherheit → Dennoch öffnen* (bis macOS 14: Rechtsklick → Öffnen).

Auf Windows (ab 10) `Raumklang-<Version>-Windows.zip` entpacken, *Raumklang.exe* starten und *Plugins installieren.bat* doppelklicken (fragt nach Administratorrechten, die VST3-Plugins kommen nach `C:\Program Files\Common Files\VST3`). Meldet SmartScreen „Der Computer wurde durch Windows geschützt“: *Weitere Informationen → Trotzdem ausführen*.

DAW und App müssen mit derselben Abtastrate laufen. Jeder Stand auf `main` ersetzt den Download durch die neueste Version. Die App sucht einmal am Tag selbst nach einer neuen Version und aktualisiert sich samt Plugins nach Rückfrage (*Hilfe → Nach Updates suchen*). Download und Update funktionieren nur, solange das Repository öffentlich ist.

## Mit KI entwickelt

Raumklang ist mit künstlicher Intelligenz entstanden. Programmcode, Tests und Dokumentation hat [Claude Code](https://claude.com/claude-code) geschrieben, ein KI-Programmierwerkzeug von Anthropic. Von mir kommen die Idee, die Anforderungen aus der Lehre, die Vorgaben zur technischen Umsetzung und die Gestaltung der Bedienung. Ich habe beschrieben, was das Werkzeug können soll und wie es umgesetzt werden soll, Zwischenstände ausprobiert, Hörtests an echten Lautsprecheraufbauten gemacht und Änderungen angefordert.

Jede Änderung läuft durch dieselben automatischen Tests (siehe [Technischer Ansatz](#technischer-ansatz)), auf macOS, Windows und Linux, und neue Stände werden an echten Aufbauten gehört, zuletzt mit zwölf Lautsprechern im Ring. Panning, Hall und Kopfhörer-Wiedergabe folgen veröffentlichten Verfahren (siehe [Literatur](#literatur)). Änderungen der KI sind in der Versionsgeschichte als Co-Autor gekennzeichnet. Wer einen Fehler findet oder eine Formel anders kennt, schreibt am besten ein [Issue](https://github.com/BenjaminJMueller/immersive-audio-suite/issues).

## Literatur

- V. Pulkki: *Virtual Sound Source Positioning Using Vector Base Amplitude Panning*. J. Audio Eng. Soc. 45(6), 1997 (VBAP)
- V. Pulkki: *Uniform Spreading of Amplitude Panned Virtual Sources*. IEEE WASPAA, 1999 (MDAP)
- T. Lossius, P. Baltazar, T. de la Hogue: *DBAP – Distance-Based Amplitude Panning*. ICMC, 2009
- F. Zotter, M. Frank: *All-Round Ambisonic Panning and Decoding*. J. Audio Eng. Soc. 60(10), 2012 (AllRAD)
- J. Daniel: *Représentation de champs acoustiques, application à la transmission et à la reproduction de scènes sonores complexes dans un contexte multimédia*. Dissertation, Université Paris 6, 2001 (max-rE)
- J.-M. Jot, A. Chaigne: *Digital Delay Networks for Designing Artificial Reverberators*. 90th AES Convention, 1991 (FDN)
- C. P. Brown, R. O. Duda: *A Structural Model for Binaural Sound Synthesis*. IEEE Trans. Speech and Audio Processing 6(5), 1998
- AES69-2022: *AES standard for file exchange, Spatial acoustic data file format* (SOFA)

## Selbst bauen

Voraussetzungen: CMake 3.22 oder neuer, ein C++20-Compiler (Xcode 15, Visual Studio 2022, GCC 12 oder Clang 15). JUCE und libmysofa werden beim Konfigurieren automatisch geladen.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release
```

Nur die Engine mit Tests, ohne JUCE: `-DRK_BUILD_APP=OFF -DRK_BUILD_PLUGINS=OFF`. Mit Sanitizern: `-DRK_SANITIZE=address,undefined` oder `-DRK_SANITIZE=thread`.

Aufbau:

| Ordner | Inhalt |
|---|---|
| `core/` | Engine ohne Abhängigkeiten: Layouts, Panning, Hall, Kopfhörer-Wiedergabe, Ausgangsstufe |
| `shared/` | Oberfläche und Projektdatei, gemeinsam für App und Plugins |
| `app/` | Standalone-App |
| `plugins/` | *Raumklang Quelle* und *Raumklang Return* |
| `tests/` | Unit-, Stress- und Fuzz-Tests der Engine |

## Lizenz

Raumklang steht unter der [GNU AGPLv3](LICENSE.md). Es baut auf [JUCE](https://juce.com) auf, das für Open-Source-Projekte unter AGPLv3 frei nutzbar ist. Weitere Bestandteile siehe [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
