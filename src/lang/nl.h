// Nederlands. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kNl[] = {
    // window
    L"Schijven",
    L"Vernieuwen",
    L"WSL-image verkleinen",
    L"Instellingen",
    L"Logboek",
    L"Kopiëren",

    // disk and volume rows
    L"Verbinden",
    L"Loskoppelen",
    L"Openen",
    L"Uitwerpen",
    L"Partitie %d, %s",
    L"Hele schijf, %s",
    L"Versleuteld, het wachtwoord wordt bij het verbinden gevraagd",
    L"Station %s: in Windows",
    L"Verbonden op %s",
    L"Verbonden op %s, alleen lezen",
    L"Servicepartities: %d",
    L"De systeemschijf is verborgen, die kan niet worden verbonden",
    L"Sluit een schijf aan en deze verschijnt hier",
    L"Eerder verbonden",

    // connect options
    L"Alleen lezen",
    L"Openen in Verkenner",
    L"Meer opties",
    L"Volumetype:",
    L"Auto",
    L"Koppelpunt:",
    L"automatisch",
    L"Distributie:",

    // connection wizard
    L"Verbindingswizard",
    L"Stap %d van 3",
    L"Welke schijf wilt u openen?",
    L"Staat uw schijf niet in de lijst? Sluit hem aan en hij verschijnt hier vanzelf.",
    L"Op welke partitie staan uw bestanden?",
    L"Laat bij twijfel staan wat al is geselecteerd.",
    L"Wat wilt u met de bestanden doen?",
    L"Bekijken en kopiëren",
    L"Veilig: er verandert niets op de schijf",
    L"Bekijken, kopiëren en wijzigen",
    L"Als u bestanden op deze schijf wilt opslaan of verwijderen",
    L"Dit kan een paar minuten duren. Als de partitie versleuteld is, wordt het wachtwoord gevraagd.",
    L"Klaar, uw bestanden zijn beschikbaar",
    L"Klik op \"%s\" om de bestanden te zien.",
    L"Kom hier terug als u klaar bent en klik op \"%s\". Trek de schijf pas daarna los.",
    L"Volgende",
    L"Vorige",

    // settings window
    L"wslpm-instellingen",
    L"Taal",
    L"Thema",
    L"Systeem",
    L"Donker",
    L"Licht",
    L"Over",
    L"Sluiten",

    // status line
    L"Gereed",
    L"Schijven vernieuwen...",
    L"Verbinden...",
    L"Loskoppelen...",
    L"'%s' (%s) verkleinen...",
    L"Geannuleerd",
    L"Herstelde koppelingen uit de vorige sessie: %d",
    L"Kan de lijst met schijven niet lezen. Klik op \"Vernieuwen\" om het opnieuw te proberen",

    // message box titles
    L"Fout",
    L"Bevestigen",
    L"WSL2 niet gevonden",
    L"LUKS-wachtwoord",
    L"Bewerking bezig",

    // prompts and messages
    L"WSL2 met een Linux-distributie is niet gevonden.\n\n"
        L"Installeer het met:  wsl --install\n"
        L"en start dit programma opnieuw.",
    L"Dit is een systeem- of opstartschijf. Koppelen aan WSL zou hem van Windows afnemen\n"
        L"en kan het systeem laten vastlopen. Koppelen is geblokkeerd.",
    L"Voer een geldig koppelpunt in: een absoluut pad zoals /mnt/data, zonder spaties, aanhalingstekens, \"..\" of backslashes.",
    L"Koppelpunt %s is al in gebruik",
    L"Voer het wachtwoord in om de LUKS-container te ontgrendelen:",
    L"Verkeerd wachtwoord of verkeerde sleutel. Probeer opnieuw:",
    L"Wachtwoord tonen",
    L"Sleutelbestand...",
    L"Kan het sleutelbestand niet lezen",
    L"Dit volume heeft %s nodig, dat ontbreekt in %s.\n\n"
        L"Nu installeren? Internet is vereist.",
    L"Windows gebruikt deze schijf: %s.\n\n"
        L"De hele schijf gaat naar WSL en deze stations verdwijnen uit Windows tot het volume is losgekoppeld.\n\n"
        L"Doorgaan?",
    L"Er zijn nog volumes verbonden.\n\n"
        L"Ja — loskoppelen en afsluiten\n"
        L"Nee — verbonden laten en afsluiten",
    L"Er is nog een bewerking bezig.\n\n"
        L"Het venster sluiten zodra die klaar is?",
    L"Er zijn volumes gekoppeld om te schrijven. Koppel ze eerst los, anders kunnen gegevens verloren gaan.",
    L"Koppel eerst alle volumes los: verkleinen sluit WSL volledig af.",
    L"Docker Desktop is actief en draait in WSL.\n\n"
        L"Verkleinen sluit WSL af: alle containers stoppen en Docker kan zijn image bezet houden. Sluit Docker Desktop liever eerst af.\n\n"
        L"De containers stoppen en doorgaan?",
    L"Geen WSL-images gevonden.",
    L"Deze image is een sparse bestand: WSL geeft vrije ruimte zelf terug aan Windows en diskpart kan hem niet verkleinen.",
    L"Kies een WSL-image om te verkleinen (alle WSL-distributies worden afgesloten):",
    L"Verkleinen",
    L"OK",
    L"Annuleren",
    L"De schijf is gekoppeld, maar er kon niet met zekerheid worden bepaald welk apparaat het in WSL is. Koppel andere schijven van dezelfde grootte los en probeer het opnieuw.",
    L"Kan de vensterklasse niet registreren",
    L"Kan het venster niet maken",

    // operation results
    L"Toegang geweigerd. Beheerdersrechten zijn vereist.",
    L"De schijf kon niet aan Windows worden teruggegeven:\n"
        L"%s",
    L"Schijf veilig uitgeworpen",
    L"Windows gaf de schijf niet vrij: een programma gebruikt hem nog. Sluit het en probeer het opnieuw.",
    L"Kan %s niet installeren in %s:\n"
        L"%s",
    L"Volume verbonden op %s",
    L"Alleen-lezen gekoppeld met het oude ntfs-stuurprogramma (de kernel heeft geen ntfs3)",
    L"Koppelfout: %s",
    L"De map %s in WSL is niet leeg en het volume zou de bestanden erin verbergen. Kies een ander koppelpunt onder \"Meer opties\".",
    L"afsluitcode %d",
    L"WSL antwoordde niet op tijd",
    L"cryptsetup-fout: %s",
    L"LVM-volumegroep niet gevonden",
    L"Geen logische volumes gevonden",
    L"%d van %d logische volumes gekoppeld",
    L"Het volume %s is in gebruik. Sluit de bestanden en vensters die ervan zijn geopend en probeer het opnieuw.\n\n"
        L"De schijf is nog verbonden, trek hem niet los.",
    L"Het volume is ontkoppeld, maar de container is nog open:\n"
        L"%s",
    L"Volume losgekoppeld",
    L"VHDX-bestand niet gevonden: %s",
    L"wsl --shutdown is mislukt",
    L"Kan het tijdelijke scriptbestand niet maken",
    L"diskpart kon de image niet verkleinen:\n"
        L"%s",
    L"VHDX verkleind: %s → %s (%s bespaard)",
};
