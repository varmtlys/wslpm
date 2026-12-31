// Français. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kFr[] = {
    // window
    L"Disques",
    L"Actualiser",
    L"Compacter une image WSL",
    L"Paramètres",
    L"Journal",
    L"Copier",

    // disk and volume rows
    L"Connecter",
    L"Déconnecter",
    L"Ouvrir",
    L"Éjecter",
    L"Partition %d, %s",
    L"Disque entier, %s",
    L"Chiffré, le mot de passe est demandé à la connexion",
    L"Lecteur %s: dans Windows",
    L"Connecté sur %s",
    L"Connecté sur %s, lecture seule",
    L"Partitions de service : %d",
    L"Le disque système est masqué, il ne peut pas être connecté",
    L"Branchez un disque et il apparaîtra ici",
    L"Connectés auparavant",

    // connect options
    L"Lecture seule",
    L"Ouvrir dans l'Explorateur",
    L"Plus d'options",
    L"Type de volume :",
    L"Auto",
    L"Point de montage :",
    L"automatique",
    L"Distribution :",

    // connection wizard
    L"Assistant de connexion",
    L"Étape %d sur 3",
    L"Quel disque voulez-vous ouvrir ?",
    L"Votre disque n'est pas dans la liste ? Branchez-le et il apparaîtra ici tout seul.",
    L"Sur quelle partition sont vos fichiers ?",
    L"En cas de doute, gardez ce qui est déjà sélectionné.",
    L"Que voulez-vous faire avec les fichiers ?",
    L"Consulter et copier",
    L"Sans risque : rien ne change sur le disque",
    L"Consulter, copier et modifier",
    L"Si vous devez enregistrer ou supprimer des fichiers sur ce disque",
    L"Cela peut prendre quelques minutes. Si la partition est chiffrée, le mot de passe vous sera demandé.",
    L"Terminé, vos fichiers sont prêts",
    L"Cliquez sur « %s » pour voir les fichiers.",
    L"Quand vous aurez fini, revenez ici et cliquez sur « %s ». Ne débranchez le disque qu'après.",
    L"Suivant",
    L"Retour",

    // settings window
    L"Paramètres de wslpm",
    L"Langue",
    L"Thème",
    L"Système",
    L"Sombre",
    L"Clair",
    L"À propos",
    L"Fermer",

    // status line
    L"Prêt",
    L"Actualisation des disques...",
    L"Connexion...",
    L"Déconnexion...",
    L"Compactage de '%s' (%s)...",
    L"Annulé",
    L"Montages restaurés de la session précédente : %d",
    L"Impossible de lire la liste des disques. Cliquez sur « Actualiser » pour réessayer",

    // message box titles
    L"Erreur",
    L"Confirmer",
    L"WSL2 introuvable",
    L"Mot de passe LUKS",
    L"Opération en cours",

    // prompts and messages
    L"WSL2 avec une distribution Linux est introuvable.\n\n"
        L"Installez-le avec :  wsl --install\n"
        L"puis redémarrez cette application.",
    L"C'est un disque système ou de démarrage. L'attacher à WSL le retirerait à Windows\n"
        L"et pourrait planter le système. Le montage est bloqué.",
    L"Saisissez un point de montage valide : un chemin absolu comme /mnt/data, sans espaces, guillemets, \"..\" ni barres obliques inverses.",
    L"Le point de montage %s est déjà utilisé",
    L"Saisissez le mot de passe pour déverrouiller le conteneur LUKS :",
    L"Mot de passe ou clé incorrects. Réessayez :",
    L"Afficher le mot de passe",
    L"Fichier de clé...",
    L"Impossible de lire le fichier de clé",
    L"Ce volume a besoin de %s, absent de %s.\n\n"
        L"L'installer maintenant ? Une connexion Internet est requise.",
    L"Windows utilise ce disque : %s.\n\n"
        L"Le disque entier passe à WSL, et ces lecteurs disparaissent de Windows jusqu'à la déconnexion du volume.\n\n"
        L"Continuer ?",
    L"Des volumes sont encore connectés.\n\n"
        L"Oui — les déconnecter et quitter\n"
        L"Non — les laisser connectés et quitter",
    L"Une opération est encore en cours.\n\n"
        L"Fermer la fenêtre dès qu'elle est terminée ?",
    L"Des volumes sont connectés en écriture. Déconnectez-les d'abord, sinon des données peuvent être perdues.",
    L"Déconnectez d'abord tous les volumes : le compactage arrête complètement WSL.",
    L"Docker Desktop est en cours d'exécution et il se trouve dans WSL.\n\n"
        L"Le compactage arrête WSL : tous les conteneurs s'arrêteront et Docker peut garder son image occupée. Il vaut mieux quitter Docker Desktop d'abord.\n\n"
        L"Arrêter les conteneurs et continuer ?",
    L"Aucune image WSL trouvée.",
    L"Cette image est un fichier clairsemé : WSL rend lui-même l'espace libre à Windows, et diskpart ne peut pas la compacter.",
    L"Choisissez une image WSL à compacter (toutes les distributions WSL seront arrêtées) :",
    L"Compacter",
    L"OK",
    L"Annuler",
    L"Le disque a été attaché, mais impossible de déterminer avec certitude quel périphérique il est dans WSL. Débranchez les autres disques de même taille et réessayez.",
    L"Impossible d'enregistrer la classe de fenêtre",
    L"Impossible de créer la fenêtre",

    // operation results
    L"Accès refusé. Les droits d'administrateur sont requis.",
    L"Le disque n'a pas pu être rendu à Windows :\n"
        L"%s",
    L"Disque éjecté en toute sécurité",
    L"Windows n'a pas libéré le disque : un programme l'utilise encore. Fermez-le et réessayez.",
    L"Impossible d'installer %s dans %s :\n"
        L"%s",
    L"Volume connecté sur %s",
    L"Monté en lecture seule avec l'ancien pilote ntfs (le noyau n'a pas ntfs3)",
    L"Erreur de montage : %s",
    L"Le dossier %s dans WSL n'est pas vide, et le volume masquerait ses fichiers. Choisissez un autre point de montage sous « Plus d'options ».",
    L"code de sortie %d",
    L"WSL n'a pas répondu à temps",
    L"Erreur cryptsetup : %s",
    L"Groupe de volumes LVM introuvable",
    L"Aucun volume logique trouvé",
    L"%d volumes logiques montés sur %d",
    L"Le volume %s est utilisé. Fermez les fichiers et fenêtres ouverts depuis celui-ci et réessayez.\n\n"
        L"Le disque est encore connecté, ne le débranchez pas.",
    L"Le volume a été démonté, mais son conteneur est encore ouvert :\n"
        L"%s",
    L"Volume déconnecté",
    L"Fichier VHDX introuvable : %s",
    L"Échec de wsl --shutdown",
    L"Impossible de créer le fichier de script temporaire",
    L"diskpart n'a pas pu compacter l'image :\n"
        L"%s",
    L"VHDX compacté : %s → %s (%s économisés)",
};
