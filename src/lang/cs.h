// Čeština. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kCs[] = {
    // window
    L"Disky",
    L"Obnovit",
    L"Zmenšit obraz WSL",
    L"Nastavení",
    L"Protokol",
    L"Kopírovat",

    // disk and volume rows
    L"Připojit",
    L"Odpojit",
    L"Otevřít",
    L"Vysunout",
    L"Oddíl %d, %s",
    L"Celý disk, %s",
    L"Zašifrováno, na heslo se zeptáme při připojení",
    L"Jednotka %s: ve Windows",
    L"Připojeno v %s",
    L"Připojeno v %s, jen pro čtení",
    L"Servisní oddíly: %d",
    L"Systémový disk je skrytý, nelze ho připojit",
    L"Zapojte disk a objeví se zde",
    L"Připojeno dříve",

    // connect options
    L"Jen pro čtení",
    L"Otevřít v Průzkumníku",
    L"Další možnosti",
    L"Typ svazku:",
    L"Auto",
    L"Přípojný bod:",
    L"automaticky",
    L"Distribuce:",

    // connection wizard
    L"Průvodce připojením",
    L"Krok %d ze 3",
    L"Který disk chcete otevřít?",
    L"Není váš disk v seznamu? Zapojte ho a sám se zde objeví.",
    L"Na kterém oddílu jsou vaše soubory?",
    L"Pokud si nejste jistí, nechte to, co je už vybrané.",
    L"Co chcete se soubory dělat?",
    L"Prohlížet a kopírovat",
    L"Bezpečné: na disku se nic nezmění",
    L"Prohlížet, kopírovat a měnit",
    L"Pokud potřebujete na tento disk něco uložit nebo z něj smazat",
    L"Může to trvat několik minut. Pokud je oddíl zašifrovaný, zeptáme se na heslo.",
    L"Hotovo, soubory jsou připravené",
    L"Kliknutím na „%s“ zobrazíte soubory.",
    L"Až skončíte, vraťte se sem a klikněte na „%s“. Teprve potom disk odpojte.",
    L"Další",
    L"Zpět",

    // settings window
    L"Nastavení wslpm",
    L"Jazyk",
    L"Motiv",
    L"Systémový",
    L"Tmavý",
    L"Světlý",
    L"O programu",
    L"Zavřít",

    // status line
    L"Připraveno",
    L"Obnovování disků...",
    L"Připojování...",
    L"Odpojování...",
    L"Zmenšování '%s' (%s)...",
    L"Zrušeno",
    L"Obnovená připojení z minulé relace: %d",
    L"Seznam disků nelze načíst. Zkuste to znovu tlačítkem „Obnovit“",

    // message box titles
    L"Chyba",
    L"Potvrzení",
    L"WSL2 nenalezeno",
    L"Heslo LUKS",
    L"Probíhá operace",

    // prompts and messages
    L"WSL2 s linuxovou distribucí nebylo nalezeno.\n\n"
        L"Nainstalujte ho příkazem:  wsl --install\n"
        L"a restartujte tento program.",
    L"Toto je systémový nebo spouštěcí disk. Připojení k WSL by ho odebralo systému Windows\n"
        L"a mohlo by způsobit pád systému. Připojení je zablokováno.",
    L"Zadejte platný přípojný bod: absolutní cestu jako /mnt/data, bez mezer, uvozovek, \"..\" a zpětných lomítek.",
    L"Přípojný bod %s se už používá",
    L"Zadejte heslo k odemknutí kontejneru LUKS:",
    L"Nesprávné heslo nebo klíč. Zkuste to znovu:",
    L"Zobrazit heslo",
    L"Soubor s klíčem...",
    L"Soubor s klíčem nelze přečíst",
    L"Tento svazek potřebuje %s, který v %s chybí.\n\n"
        L"Nainstalovat nyní? Je potřeba internet.",
    L"Windows používá tento disk: %s.\n\n"
        L"Celý disk přejde do WSL a tyto jednotky zmizí z Windows, dokud svazek neodpojíte.\n\n"
        L"Pokračovat?",
    L"Některé svazky jsou stále připojené.\n\n"
        L"Ano — odpojit je a ukončit\n"
        L"Ne — nechat je připojené a ukončit",
    L"Operace stále probíhá.\n\n"
        L"Zavřít okno, jakmile skončí?",
    L"Jsou připojeny svazky pro zápis. Nejprve je odpojte, jinak může dojít ke ztrátě dat.",
    L"Nejprve odpojte všechny svazky: zmenšení WSL úplně vypne.",
    L"Docker Desktop běží a je umístěn ve WSL.\n\n"
        L"Zmenšení vypne WSL: všechny kontejnery se zastaví a Docker může svůj obraz dál používat. Lepší je nejprve Docker Desktop ukončit.\n\n"
        L"Zastavit kontejnery a pokračovat?",
    L"Nebyly nalezeny žádné obrazy WSL.",
    L"Tento obraz je řídký soubor: WSL vrací volné místo systému Windows samo a diskpart ho zmenšit neumí.",
    L"Vyberte obraz WSL ke zmenšení (všechny distribuce WSL budou vypnuty):",
    L"Zmenšit",
    L"OK",
    L"Zrušit",
    L"Disk byl připojen, ale nepodařilo se s jistotou určit, které je to zařízení uvnitř WSL. Odpojte ostatní disky stejné velikosti a zkuste to znovu.",
    L"Nepodařilo se zaregistrovat třídu okna",
    L"Nepodařilo se vytvořit okno",

    // operation results
    L"Přístup odepřen. Jsou vyžadována oprávnění správce.",
    L"Disk se nepodařilo vrátit systému Windows:\n"
        L"%s",
    L"Disk bezpečně vysunut",
    L"Windows disk neuvolnil: nějaký program ho stále používá. Zavřete ho a zkuste to znovu.",
    L"Nepodařilo se nainstalovat %s v %s:\n"
        L"%s",
    L"Svazek připojen v %s",
    L"Připojeno jen pro čtení starým ovladačem ntfs (jádro nemá ntfs3)",
    L"Chyba připojení: %s",
    L"Složka %s ve WSL není prázdná a svazek by zakryl její soubory. Zvolte jiný přípojný bod v části „Další možnosti“.",
    L"návratový kód %d",
    L"WSL neodpovědělo včas",
    L"Chyba cryptsetup: %s",
    L"Skupina svazků LVM nenalezena",
    L"Nebyly nalezeny žádné logické svazky",
    L"Připojeno %d z %d logických svazků",
    L"Svazek %s se používá. Zavřete soubory a okna, které jsou z něj otevřené, a zkuste to znovu.\n\n"
        L"Disk je stále připojený, neodpojujte ho.",
    L"Svazek byl odpojen, ale jeho kontejner je stále otevřený:\n"
        L"%s",
    L"Svazek odpojen",
    L"Soubor VHDX nenalezen: %s",
    L"Příkaz wsl --shutdown selhal",
    L"Nepodařilo se vytvořit dočasný soubor skriptu",
    L"diskpart nedokázal obraz zmenšit:\n"
        L"%s",
    L"VHDX zmenšen: %s → %s (ušetřeno %s)",
};
