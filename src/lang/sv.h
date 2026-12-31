// Svenska. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kSv[] = {
    // window
    L"Diskar",
    L"Uppdatera",
    L"Komprimera WSL-avbildning",
    L"Inställningar",
    L"Logg",
    L"Kopiera",

    // disk and volume rows
    L"Anslut",
    L"Koppla från",
    L"Öppna",
    L"Mata ut",
    L"Partition %d, %s",
    L"Hela disken, %s",
    L"Krypterad, lösenordet efterfrågas vid anslutning",
    L"Enhet %s: i Windows",
    L"Ansluten på %s",
    L"Ansluten på %s, skrivskyddad",
    L"Tjänstpartitioner: %d",
    L"Systemdisken är dold, den kan inte anslutas",
    L"Koppla in en disk så visas den här",
    L"Anslutna tidigare",

    // connect options
    L"Skrivskyddad",
    L"Öppna i Utforskaren",
    L"Fler alternativ",
    L"Volymtyp:",
    L"Auto",
    L"Monteringspunkt:",
    L"automatisk",
    L"Distribution:",

    // connection wizard
    L"Anslutningsguide",
    L"Steg %d av 3",
    L"Vilken disk vill du öppna?",
    L"Finns din disk inte i listan? Koppla in den så visas den här av sig själv.",
    L"På vilken partition finns dina filer?",
    L"Om du är osäker, behåll det som redan är valt.",
    L"Vad vill du göra med filerna?",
    L"Visa och kopiera",
    L"Säkert: inget ändras på disken",
    L"Visa, kopiera och ändra",
    L"Om du behöver spara filer på disken eller ta bort några",
    L"Det kan ta några minuter. Om partitionen är krypterad efterfrågas lösenordet.",
    L"Klart, dina filer är tillgängliga",
    L"Tryck på \"%s\" för att se filerna.",
    L"När du är klar, kom tillbaka hit och tryck på \"%s\". Dra ur disken först därefter.",
    L"Nästa",
    L"Tillbaka",

    // settings window
    L"wslpm-inställningar",
    L"Språk",
    L"Tema",
    L"System",
    L"Mörkt",
    L"Ljust",
    L"Om",
    L"Stäng",

    // status line
    L"Klar",
    L"Uppdaterar diskar...",
    L"Ansluter...",
    L"Kopplar från...",
    L"Komprimerar '%s' (%s)...",
    L"Avbrutet",
    L"Återställda monteringar från föregående session: %d",
    L"Det gick inte att läsa listan över diskar. Tryck på \"Uppdatera\" för att försöka igen",

    // message box titles
    L"Fel",
    L"Bekräfta",
    L"WSL2 hittades inte",
    L"LUKS-lösenord",
    L"Åtgärd pågår",

    // prompts and messages
    L"WSL2 med en Linux-distribution hittades inte.\n\n"
        L"Installera med:  wsl --install\n"
        L"och starta om programmet.",
    L"Det här är en system- eller startdisk. Att ansluta den till WSL skulle ta den från Windows\n"
        L"och kan krascha systemet. Monteringen är spärrad.",
    L"Ange en giltig monteringspunkt: en absolut sökväg som /mnt/data, utan blanksteg, citattecken, \"..\" eller omvända snedstreck.",
    L"Monteringspunkten %s används redan",
    L"Ange lösenordet för att låsa upp LUKS-behållaren:",
    L"Fel lösenord eller nyckel. Försök igen:",
    L"Visa lösenord",
    L"Nyckelfil...",
    L"Det gick inte att läsa nyckelfilen",
    L"Den här volymen behöver %s, som saknas i %s.\n\n"
        L"Installera nu? Internet krävs.",
    L"Windows använder den här disken: %s.\n\n"
        L"Hela disken går över till WSL, och de här enheterna försvinner från Windows tills volymen kopplas från.\n\n"
        L"Fortsätta?",
    L"Några volymer är fortfarande anslutna.\n\n"
        L"Ja — koppla från dem och avsluta\n"
        L"Nej — lämna dem anslutna och avsluta",
    L"En åtgärd pågår fortfarande.\n\n"
        L"Stänga fönstret så snart den är klar?",
    L"Volymer är anslutna för skrivning. Koppla från dem först, annars kan data gå förlorade.",
    L"Koppla från alla volymer först: komprimeringen stänger av WSL helt.",
    L"Docker Desktop körs och finns i WSL.\n\n"
        L"Komprimeringen stänger av WSL: alla behållare stoppas och Docker kan hålla sin avbildning upptagen. Avsluta helst Docker Desktop först.\n\n"
        L"Stoppa behållarna och fortsätta?",
    L"Inga WSL-avbildningar hittades.",
    L"Den här avbildningen är en gles fil: WSL lämnar själv tillbaka ledigt utrymme till Windows, och diskpart kan inte komprimera den.",
    L"Välj en WSL-avbildning att komprimera (alla WSL-distributioner stängs av):",
    L"Komprimera",
    L"OK",
    L"Avbryt",
    L"Disken anslöts, men det gick inte att säkert avgöra vilken enhet den är i WSL. Koppla ur andra diskar av samma storlek och försök igen.",
    L"Det gick inte att registrera fönsterklassen",
    L"Det gick inte att skapa fönstret",

    // operation results
    L"Åtkomst nekad. Administratörsbehörighet krävs.",
    L"Disken kunde inte lämnas tillbaka till Windows:\n"
        L"%s",
    L"Disken har matats ut säkert",
    L"Windows släppte inte disken: ett program använder den fortfarande. Stäng det och försök igen.",
    L"Det gick inte att installera %s i %s:\n"
        L"%s",
    L"Volymen är ansluten på %s",
    L"Monterad skrivskyddad med den gamla ntfs-drivrutinen (kärnan saknar ntfs3)",
    L"Monteringsfel: %s",
    L"Mappen %s i WSL är inte tom, och volymen skulle dölja dess filer. Välj en annan monteringspunkt under \"Fler alternativ\".",
    L"slutkod %d",
    L"WSL svarade inte i tid",
    L"cryptsetup-fel: %s",
    L"LVM-volymgruppen hittades inte",
    L"Inga logiska volymer hittades",
    L"Monterade %d av %d logiska volymer",
    L"Volymen %s används. Stäng filer och fönster som öppnats från den och försök igen.\n\n"
        L"Disken är fortfarande ansluten, dra inte ur den.",
    L"Volymen avmonterades, men dess behållare är fortfarande öppen:\n"
        L"%s",
    L"Volymen är frånkopplad",
    L"VHDX-filen hittades inte: %s",
    L"wsl --shutdown misslyckades",
    L"Det gick inte att skapa den tillfälliga skriptfilen",
    L"diskpart kunde inte komprimera avbildningen:\n"
        L"%s",
    L"VHDX komprimerad: %s → %s (sparade %s)",
};
