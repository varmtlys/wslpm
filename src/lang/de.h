// Deutsch. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kDe[] = {
    // window
    L"Datenträger",
    L"Aktualisieren",
    L"WSL-Abbild verkleinern",
    L"Einstellungen",
    L"Protokoll",
    L"Kopieren",

    // disk and volume rows
    L"Verbinden",
    L"Trennen",
    L"Öffnen",
    L"Auswerfen",
    L"Partition %d, %s",
    L"Ganzer Datenträger, %s",
    L"Verschlüsselt, das Passwort wird beim Verbinden abgefragt",
    L"Laufwerk %s: in Windows",
    L"Verbunden unter %s",
    L"Verbunden unter %s, schreibgeschützt",
    L"Dienstpartitionen: %d",
    L"Der Systemdatenträger ist ausgeblendet, er kann nicht verbunden werden",
    L"Schließen Sie einen Datenträger an, er erscheint dann hier",
    L"Früher verbunden",

    // connect options
    L"Nur lesen",
    L"Im Explorer öffnen",
    L"Weitere Optionen",
    L"Volumetyp:",
    L"Auto",
    L"Einhängepunkt:",
    L"automatisch",
    L"Distribution:",

    // connection wizard
    L"Verbindungsassistent",
    L"Schritt %d von 3",
    L"Welchen Datenträger möchten Sie öffnen?",
    L"Ihr Datenträger ist nicht in der Liste? Schließen Sie ihn an, er erscheint dann von selbst.",
    L"Auf welcher Partition liegen Ihre Dateien?",
    L"Wenn Sie unsicher sind, lassen Sie die Auswahl, wie sie ist.",
    L"Was möchten Sie mit den Dateien tun?",
    L"Ansehen und kopieren",
    L"Sicher: Auf dem Datenträger ändert sich nichts",
    L"Ansehen, kopieren und ändern",
    L"Wenn Sie Dateien auf diesem Datenträger speichern oder löschen möchten",
    L"Das kann einige Minuten dauern. Ist die Partition verschlüsselt, wird das Passwort abgefragt.",
    L"Fertig, Ihre Dateien sind bereit",
    L"Klicken Sie auf „%s“, um die Dateien zu sehen.",
    L"Wenn Sie fertig sind, kehren Sie hierher zurück und klicken Sie auf „%s“. Ziehen Sie den Datenträger erst danach ab.",
    L"Weiter",
    L"Zurück",

    // settings window
    L"wslpm-Einstellungen",
    L"Sprache",
    L"Design",
    L"System",
    L"Dunkel",
    L"Hell",
    L"Info",
    L"Schließen",

    // status line
    L"Bereit",
    L"Datenträger werden aktualisiert...",
    L"Verbinden...",
    L"Trennen...",
    L"'%s' (%s) wird verkleinert...",
    L"Abgebrochen",
    L"Aus der letzten Sitzung wiederhergestellte Einhängungen: %d",
    L"Die Liste der Datenträger konnte nicht gelesen werden. Versuchen Sie es mit „Aktualisieren“ erneut",

    // message box titles
    L"Fehler",
    L"Bestätigen",
    L"WSL2 nicht gefunden",
    L"LUKS-Passwort",
    L"Vorgang läuft",

    // prompts and messages
    L"WSL2 mit einer Linux-Distribution wurde nicht gefunden.\n\n"
        L"Installieren Sie es mit:  wsl --install\n"
        L"und starten Sie dieses Programm neu.",
    L"Dies ist ein System- oder Startdatenträger. Das Anschließen an WSL würde ihn Windows wegnehmen\n"
        L"und kann das System abstürzen lassen. Das Einhängen ist gesperrt.",
    L"Geben Sie einen gültigen Einhängepunkt ein: einen absoluten Pfad wie /mnt/data, ohne Leerzeichen, Anführungszeichen, \"..\" oder umgekehrte Schrägstriche.",
    L"Der Einhängepunkt %s wird bereits verwendet",
    L"Geben Sie das Passwort zum Entsperren des LUKS-Containers ein:",
    L"Falsches Passwort oder falscher Schlüssel. Bitte erneut versuchen:",
    L"Passwort anzeigen",
    L"Schlüsseldatei...",
    L"Die Schlüsseldatei konnte nicht gelesen werden",
    L"Dieses Volume benötigt %s, das in %s fehlt.\n\n"
        L"Jetzt installieren? Eine Internetverbindung ist erforderlich.",
    L"Windows verwendet diesen Datenträger: %s.\n\n"
        L"Der gesamte Datenträger geht an WSL, und diese Laufwerke verschwinden aus Windows, bis das Volume getrennt wird.\n\n"
        L"Fortfahren?",
    L"Einige Volumes sind noch verbunden.\n\n"
        L"Ja — trennen und beenden\n"
        L"Nein — verbunden lassen und beenden",
    L"Ein Vorgang läuft noch.\n\n"
        L"Das Fenster schließen, sobald er fertig ist?",
    L"Volumes sind zum Schreiben verbunden. Trennen Sie sie zuerst, sonst können Daten verloren gehen.",
    L"Trennen Sie zuerst alle Volumes: Das Verkleinern beendet WSL vollständig.",
    L"Docker Desktop läuft, und es läuft in WSL.\n\n"
        L"Das Verkleinern beendet WSL: Alle Container werden angehalten, und Docker kann sein Abbild weiter belegen. Beenden Sie Docker Desktop besser vorher.\n\n"
        L"Container anhalten und fortfahren?",
    L"Keine WSL-Abbilder gefunden.",
    L"Dieses Abbild ist eine Sparse-Datei: WSL gibt freien Platz selbst an Windows zurück, und diskpart kann es nicht verkleinern.",
    L"Wählen Sie ein WSL-Abbild zum Verkleinern (alle WSL-Distributionen werden beendet):",
    L"Verkleinern",
    L"OK",
    L"Abbrechen",
    L"Der Datenträger wurde angeschlossen, aber es ließ sich nicht sicher feststellen, welches Gerät er in WSL ist. Trennen Sie andere Datenträger gleicher Größe und versuchen Sie es erneut.",
    L"Die Fensterklasse konnte nicht registriert werden",
    L"Das Fenster konnte nicht erstellt werden",

    // operation results
    L"Zugriff verweigert. Administratorrechte sind erforderlich.",
    L"Der Datenträger konnte nicht an Windows zurückgegeben werden:\n"
        L"%s",
    L"Datenträger sicher ausgeworfen",
    L"Windows gibt den Datenträger nicht frei: Ein Programm verwendet ihn noch. Schließen Sie es und versuchen Sie es erneut.",
    L"%s konnte in %s nicht installiert werden:\n"
        L"%s",
    L"Volume verbunden unter %s",
    L"Schreibgeschützt mit dem alten ntfs-Treiber eingehängt (der Kernel hat kein ntfs3)",
    L"Fehler beim Einhängen: %s",
    L"Der Ordner %s in WSL ist nicht leer, und das Volume würde seine Dateien verdecken. Wählen Sie unter „Weitere Optionen“ einen anderen Einhängepunkt.",
    L"Exitcode %d",
    L"WSL hat nicht rechtzeitig geantwortet",
    L"cryptsetup-Fehler: %s",
    L"LVM-Volumegruppe nicht gefunden",
    L"Keine logischen Volumes gefunden",
    L"%d von %d logischen Volumes eingehängt",
    L"Das Volume %s wird verwendet. Schließen Sie die daraus geöffneten Dateien und Fenster und versuchen Sie es erneut.\n\n"
        L"Der Datenträger ist noch verbunden, ziehen Sie ihn nicht ab.",
    L"Das Volume wurde ausgehängt, aber sein Container ist noch offen:\n"
        L"%s",
    L"Volume getrennt",
    L"VHDX-Datei nicht gefunden: %s",
    L"wsl --shutdown ist fehlgeschlagen",
    L"Die temporäre Skriptdatei konnte nicht erstellt werden",
    L"diskpart konnte das Abbild nicht verkleinern:\n"
        L"%s",
    L"VHDX verkleinert: %s → %s (%s gespart)",
};
