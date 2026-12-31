// Polski. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kPl[] = {
    // window
    L"Dyski",
    L"Odśwież",
    L"Zmniejsz obraz WSL",
    L"Ustawienia",
    L"Dziennik",
    L"Kopiuj",

    // disk and volume rows
    L"Podłącz",
    L"Odłącz",
    L"Otwórz",
    L"Wysuń",
    L"Partycja %d, %s",
    L"Cały dysk, %s",
    L"Zaszyfrowany, o hasło zapytamy przy podłączaniu",
    L"Dysk %s: w Windows",
    L"Podłączony w %s",
    L"Podłączony w %s, tylko do odczytu",
    L"Partycje serwisowe: %d",
    L"Dysk systemowy jest ukryty, nie można go podłączyć",
    L"Podłącz dysk, a pojawi się tutaj",
    L"Podłączone wcześniej",

    // connect options
    L"Tylko odczyt",
    L"Otwórz w Eksploratorze",
    L"Więcej opcji",
    L"Typ woluminu:",
    L"Auto",
    L"Punkt montowania:",
    L"automatycznie",
    L"Dystrybucja:",

    // connection wizard
    L"Kreator podłączania",
    L"Krok %d z 3",
    L"Który dysk chcesz otworzyć?",
    L"Nie ma Twojego dysku na liście? Podłącz go, a sam się tutaj pojawi.",
    L"Na której partycji są Twoje pliki?",
    L"Jeśli nie masz pewności, zostaw to, co jest już zaznaczone.",
    L"Co chcesz robić z plikami?",
    L"Przeglądać i kopiować",
    L"Bezpiecznie: na dysku nic się nie zmieni",
    L"Przeglądać, kopiować i zmieniać",
    L"Jeśli chcesz zapisać pliki na tym dysku lub coś usunąć",
    L"To może potrwać kilka minut. Jeśli partycja jest zaszyfrowana, pojawi się pytanie o hasło.",
    L"Gotowe, pliki są dostępne",
    L"Kliknij „%s”, aby zobaczyć pliki.",
    L"Gdy skończysz, wróć tutaj i kliknij „%s”. Dopiero potem odłącz dysk.",
    L"Dalej",
    L"Wstecz",

    // settings window
    L"Ustawienia wslpm",
    L"Język",
    L"Motyw",
    L"Systemowy",
    L"Ciemny",
    L"Jasny",
    L"O programie",
    L"Zamknij",

    // status line
    L"Gotowe",
    L"Odświeżanie dysków...",
    L"Podłączanie...",
    L"Odłączanie...",
    L"Zmniejszanie '%s' (%s)...",
    L"Anulowano",
    L"Przywrócone montowania z poprzedniej sesji: %d",
    L"Nie udało się odczytać listy dysków. Kliknij „Odśwież”, aby spróbować ponownie",

    // message box titles
    L"Błąd",
    L"Potwierdzenie",
    L"Nie znaleziono WSL2",
    L"Hasło LUKS",
    L"Trwa operacja",

    // prompts and messages
    L"Nie znaleziono WSL2 z dystrybucją Linuksa.\n\n"
        L"Zainstaluj poleceniem:  wsl --install\n"
        L"i uruchom program ponownie.",
    L"To dysk systemowy lub rozruchowy. Podłączenie do WSL odebrałoby go systemowi Windows\n"
        L"i mogłoby spowodować awarię. Montowanie jest zablokowane.",
    L"Podaj poprawny punkt montowania: ścieżkę bezwzględną, np. /mnt/data, bez spacji, cudzysłowów, \"..\" i ukośników odwrotnych.",
    L"Punkt montowania %s jest już używany",
    L"Podaj hasło, aby odblokować kontener LUKS:",
    L"Błędne hasło lub klucz. Spróbuj ponownie:",
    L"Pokaż hasło",
    L"Plik klucza...",
    L"Nie można odczytać pliku klucza",
    L"Ten wolumin wymaga pakietu %s, którego brakuje w %s.\n\n"
        L"Zainstalować teraz? Wymagany jest internet.",
    L"Windows używa tego dysku: %s.\n\n"
        L"Cały dysk przejdzie do WSL, a te litery znikną z Windows do czasu odłączenia woluminu.\n\n"
        L"Kontynuować?",
    L"Niektóre woluminy są nadal podłączone.\n\n"
        L"Tak — odłącz je i zakończ\n"
        L"Nie — pozostaw je podłączone i zakończ",
    L"Operacja nadal trwa.\n\n"
        L"Zamknąć okno, gdy się zakończy?",
    L"Podłączone są woluminy do zapisu. Najpierw je odłącz, inaczej dane mogą zostać utracone.",
    L"Najpierw odłącz wszystkie woluminy: zmniejszanie całkowicie wyłącza WSL.",
    L"Docker Desktop działa, a znajduje się w WSL.\n\n"
        L"Zmniejszanie wyłącza WSL: wszystkie kontenery się zatrzymają, a Docker może nadal zajmować swój obraz. Lepiej najpierw zamknąć Docker Desktop.\n\n"
        L"Zatrzymać kontenery i kontynuować?",
    L"Nie znaleziono obrazów WSL.",
    L"Ten obraz jest plikiem rozrzedzonym: WSL sam oddaje wolne miejsce systemowi Windows, a diskpart nie może go zmniejszyć.",
    L"Wybierz obraz WSL do zmniejszenia (wszystkie dystrybucje WSL zostaną wyłączone):",
    L"Zmniejsz",
    L"OK",
    L"Anuluj",
    L"Dysk został podłączony, ale nie udało się jednoznacznie ustalić, którym urządzeniem jest w WSL. Odłącz inne dyski o tym samym rozmiarze i spróbuj ponownie.",
    L"Nie udało się zarejestrować klasy okna",
    L"Nie udało się utworzyć okna",

    // operation results
    L"Odmowa dostępu. Wymagane są uprawnienia administratora.",
    L"Nie udało się zwrócić dysku do Windows:\n"
        L"%s",
    L"Dysk bezpiecznie wysunięty",
    L"Windows nie zwolnił dysku: nadal używa go jakiś program. Zamknij go i spróbuj ponownie.",
    L"Nie udało się zainstalować %s w %s:\n"
        L"%s",
    L"Wolumin podłączony w %s",
    L"Zamontowano tylko do odczytu starym sterownikiem ntfs (jądro nie ma ntfs3)",
    L"Błąd montowania: %s",
    L"Folder %s w WSL nie jest pusty, a wolumin zasłoniłby jego pliki. Wybierz inny punkt montowania w sekcji „Więcej opcji”.",
    L"kod wyjścia %d",
    L"WSL nie odpowiedział na czas",
    L"Błąd cryptsetup: %s",
    L"Nie znaleziono grupy woluminów LVM",
    L"Nie znaleziono woluminów logicznych",
    L"Zamontowano %d z %d woluminów logicznych",
    L"Wolumin %s jest używany. Zamknij otwarte z niego pliki i okna i spróbuj ponownie.\n\n"
        L"Dysk jest nadal podłączony, nie odłączaj go.",
    L"Wolumin został odmontowany, ale jego kontener jest nadal otwarty:\n"
        L"%s",
    L"Wolumin odłączony",
    L"Nie znaleziono pliku VHDX: %s",
    L"Polecenie wsl --shutdown nie powiodło się",
    L"Nie udało się utworzyć tymczasowego pliku skryptu",
    L"diskpart nie zdołał zmniejszyć obrazu:\n"
        L"%s",
    L"Zmniejszono VHDX: %s → %s (zaoszczędzono %s)",
};
