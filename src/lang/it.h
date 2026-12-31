// Italiano. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kIt[] = {
    // window
    L"Dischi",
    L"Aggiorna",
    L"Compatta immagine WSL",
    L"Impostazioni",
    L"Registro",
    L"Copia",

    // disk and volume rows
    L"Connetti",
    L"Disconnetti",
    L"Apri",
    L"Espelli",
    L"Partizione %d, %s",
    L"Disco intero, %s",
    L"Cifrato, la password viene chiesta alla connessione",
    L"Unità %s: in Windows",
    L"Connesso in %s",
    L"Connesso in %s, sola lettura",
    L"Partizioni di servizio: %d",
    L"Il disco di sistema è nascosto, non può essere connesso",
    L"Collega un disco e apparirà qui",
    L"Connessi in precedenza",

    // connect options
    L"Sola lettura",
    L"Apri in Esplora file",
    L"Altre opzioni",
    L"Tipo di volume:",
    L"Auto",
    L"Punto di montaggio:",
    L"automatico",
    L"Distribuzione:",

    // connection wizard
    L"Connessione guidata",
    L"Passaggio %d di 3",
    L"Quale disco vuoi aprire?",
    L"Il tuo disco non è nell'elenco? Collegalo e apparirà qui da solo.",
    L"In quale partizione sono i tuoi file?",
    L"In caso di dubbio, lascia ciò che è già selezionato.",
    L"Che cosa vuoi fare con i file?",
    L"Vedere e copiare",
    L"Sicuro: sul disco non cambia nulla",
    L"Vedere, copiare e modificare",
    L"Se devi salvare file su questo disco o eliminarne alcuni",
    L"Può richiedere alcuni minuti. Se la partizione è cifrata, verrà chiesta la password.",
    L"Fatto, i tuoi file sono pronti",
    L"Premi \"%s\" per vedere i file.",
    L"Quando hai finito, torna qui e premi \"%s\". Scollega il disco solo dopo.",
    L"Avanti",
    L"Indietro",

    // settings window
    L"Impostazioni di wslpm",
    L"Lingua",
    L"Tema",
    L"Sistema",
    L"Scuro",
    L"Chiaro",
    L"Informazioni",
    L"Chiudi",

    // status line
    L"Pronto",
    L"Aggiornamento dischi...",
    L"Connessione...",
    L"Disconnessione...",
    L"Compattazione di '%s' (%s)...",
    L"Annullato",
    L"Montaggi ripristinati dalla sessione precedente: %d",
    L"Impossibile leggere l'elenco dei dischi. Premi \"Aggiorna\" per riprovare",

    // message box titles
    L"Errore",
    L"Conferma",
    L"WSL2 non trovato",
    L"Password LUKS",
    L"Operazione in corso",

    // prompts and messages
    L"WSL2 con una distribuzione Linux non è stato trovato.\n\n"
        L"Installalo con:  wsl --install\n"
        L"e riavvia questa applicazione.",
    L"Questo è un disco di sistema o di avvio. Collegarlo a WSL lo toglierebbe a Windows\n"
        L"e può bloccare il sistema. Il montaggio è impedito.",
    L"Inserisci un punto di montaggio valido: un percorso assoluto come /mnt/data, senza spazi, virgolette, \"..\" o barre rovesciate.",
    L"Il punto di montaggio %s è già in uso",
    L"Inserisci la password per sbloccare il contenitore LUKS:",
    L"Password o chiave errata. Riprova:",
    L"Mostra password",
    L"File chiave...",
    L"Impossibile leggere il file chiave",
    L"Questo volume richiede %s, che manca in %s.\n\n"
        L"Installarlo ora? Serve una connessione a Internet.",
    L"Windows usa questo disco: %s.\n\n"
        L"L'intero disco passa a WSL e queste unità spariscono da Windows finché il volume non viene disconnesso.\n\n"
        L"Continuare?",
    L"Alcuni volumi sono ancora connessi.\n\n"
        L"Sì — disconnetterli e uscire\n"
        L"No — lasciarli connessi e uscire",
    L"Un'operazione è ancora in corso.\n\n"
        L"Chiudere la finestra appena termina?",
    L"Ci sono volumi connessi in scrittura. Disconnettili prima, altrimenti si possono perdere dati.",
    L"Disconnetti prima tutti i volumi: la compattazione arresta completamente WSL.",
    L"Docker Desktop è in esecuzione e risiede in WSL.\n\n"
        L"La compattazione arresta WSL: tutti i contenitori si fermeranno e Docker potrebbe tenere occupata la sua immagine. È meglio chiudere prima Docker Desktop.\n\n"
        L"Fermare i contenitori e continuare?",
    L"Nessuna immagine WSL trovata.",
    L"Questa immagine è un file sparse: WSL restituisce da solo lo spazio libero a Windows e diskpart non può compattarla.",
    L"Seleziona un'immagine WSL da compattare (tutte le distribuzioni WSL verranno arrestate):",
    L"Compatta",
    L"OK",
    L"Annulla",
    L"Il disco è stato collegato, ma non è stato possibile stabilire con certezza quale dispositivo sia in WSL. Scollega gli altri dischi della stessa dimensione e riprova.",
    L"Impossibile registrare la classe della finestra",
    L"Impossibile creare la finestra",

    // operation results
    L"Accesso negato. Sono richiesti i privilegi di amministratore.",
    L"Impossibile restituire il disco a Windows:\n"
        L"%s",
    L"Disco espulso in sicurezza",
    L"Windows non ha rilasciato il disco: un programma lo sta ancora usando. Chiudilo e riprova.",
    L"Impossibile installare %s in %s:\n"
        L"%s",
    L"Volume connesso in %s",
    L"Montato in sola lettura con il vecchio driver ntfs (il kernel non ha ntfs3)",
    L"Errore di montaggio: %s",
    L"La cartella %s in WSL non è vuota e il volume ne nasconderebbe i file. Scegli un altro punto di montaggio in \"Altre opzioni\".",
    L"codice di uscita %d",
    L"WSL non ha risposto in tempo",
    L"Errore di cryptsetup: %s",
    L"Gruppo di volumi LVM non trovato",
    L"Nessun volume logico trovato",
    L"Montati %d volumi logici su %d",
    L"Il volume %s è in uso. Chiudi i file e le finestre aperti da esso e riprova.\n\n"
        L"Il disco è ancora connesso, non scollegarlo.",
    L"Il volume è stato smontato, ma il suo contenitore è ancora aperto:\n"
        L"%s",
    L"Volume disconnesso",
    L"File VHDX non trovato: %s",
    L"wsl --shutdown non riuscito",
    L"Impossibile creare il file di script temporaneo",
    L"diskpart non è riuscito a compattare l'immagine:\n"
        L"%s",
    L"VHDX compattato: %s → %s (risparmiati %s)",
};
