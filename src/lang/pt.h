// Português. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kPt[] = {
    // window
    L"Discos",
    L"Atualizar",
    L"Compactar imagem WSL",
    L"Configurações",
    L"Registro",
    L"Copiar",

    // disk and volume rows
    L"Conectar",
    L"Desconectar",
    L"Abrir",
    L"Ejetar",
    L"Partição %d, %s",
    L"Disco inteiro, %s",
    L"Criptografado, a senha é pedida ao conectar",
    L"Unidade %s: no Windows",
    L"Conectado em %s",
    L"Conectado em %s, somente leitura",
    L"Partições de serviço: %d",
    L"O disco do sistema está oculto, não pode ser conectado",
    L"Conecte um disco e ele aparecerá aqui",
    L"Conectados antes",

    // connect options
    L"Somente leitura",
    L"Abrir no Explorador",
    L"Mais opções",
    L"Tipo de volume:",
    L"Auto",
    L"Ponto de montagem:",
    L"automático",
    L"Distribuição:",

    // connection wizard
    L"Assistente de conexão",
    L"Etapa %d de 3",
    L"Qual disco você quer abrir?",
    L"Seu disco não está na lista? Conecte-o e ele aparecerá aqui sozinho.",
    L"Em qual partição estão os seus arquivos?",
    L"Em caso de dúvida, mantenha o que já está selecionado.",
    L"O que você quer fazer com os arquivos?",
    L"Ver e copiar",
    L"Seguro: nada muda no disco",
    L"Ver, copiar e alterar",
    L"Se você precisa salvar arquivos neste disco ou excluir alguns",
    L"Isso pode levar alguns minutos. Se a partição for criptografada, a senha será pedida.",
    L"Pronto, seus arquivos estão disponíveis",
    L"Clique em \"%s\" para ver os arquivos.",
    L"Quando terminar, volte aqui e clique em \"%s\". Só depois disso remova o disco.",
    L"Avançar",
    L"Voltar",

    // settings window
    L"Configurações do wslpm",
    L"Idioma",
    L"Tema",
    L"Sistema",
    L"Escuro",
    L"Claro",
    L"Sobre",
    L"Fechar",

    // status line
    L"Pronto",
    L"Atualizando discos...",
    L"Conectando...",
    L"Desconectando...",
    L"Compactando '%s' (%s)...",
    L"Cancelado",
    L"Montagens restauradas da sessão anterior: %d",
    L"Não foi possível ler a lista de discos. Clique em \"Atualizar\" para tentar de novo",

    // message box titles
    L"Erro",
    L"Confirmar",
    L"WSL2 não encontrado",
    L"Senha LUKS",
    L"Operação em andamento",

    // prompts and messages
    L"WSL2 com uma distribuição Linux não foi encontrado.\n\n"
        L"Instale com:  wsl --install\n"
        L"e reinicie este aplicativo.",
    L"Este é um disco do sistema ou de inicialização. Anexá-lo ao WSL o tiraria do Windows\n"
        L"e pode travar o sistema. A montagem está bloqueada.",
    L"Informe um ponto de montagem válido: um caminho absoluto como /mnt/data, sem espaços, aspas, \"..\" ou barras invertidas.",
    L"O ponto de montagem %s já está em uso",
    L"Digite a senha para desbloquear o contêiner LUKS:",
    L"Senha ou chave incorreta. Tente novamente:",
    L"Mostrar senha",
    L"Arquivo de chave...",
    L"Não foi possível ler o arquivo de chave",
    L"Este volume precisa de %s, que não existe em %s.\n\n"
        L"Instalar agora? É necessário acesso à internet.",
    L"O Windows usa este disco: %s.\n\n"
        L"O disco inteiro passa para o WSL, e essas unidades somem do Windows até o volume ser desconectado.\n\n"
        L"Continuar?",
    L"Alguns volumes ainda estão conectados.\n\n"
        L"Sim — desconectá-los e sair\n"
        L"Não — deixá-los conectados e sair",
    L"Uma operação ainda está em andamento.\n\n"
        L"Fechar a janela assim que ela terminar?",
    L"Há volumes conectados para gravação. Desconecte-os primeiro, ou dados podem ser perdidos.",
    L"Desconecte todos os volumes primeiro: a compactação encerra o WSL por completo.",
    L"O Docker Desktop está em execução e fica dentro do WSL.\n\n"
        L"A compactação encerra o WSL: todos os contêineres vão parar e o Docker pode manter a imagem ocupada. É melhor sair do Docker Desktop antes.\n\n"
        L"Parar os contêineres e continuar?",
    L"Nenhuma imagem WSL encontrada.",
    L"Esta imagem é um arquivo esparso: o próprio WSL devolve o espaço livre ao Windows, e o diskpart não consegue compactá-la.",
    L"Selecione uma imagem WSL para compactar (todas as distribuições WSL serão encerradas):",
    L"Compactar",
    L"OK",
    L"Cancelar",
    L"O disco foi anexado, mas não foi possível saber com certeza qual dispositivo ele é dentro do WSL. Desconecte outros discos do mesmo tamanho e tente novamente.",
    L"Falha ao registrar a classe da janela",
    L"Falha ao criar a janela",

    // operation results
    L"Acesso negado. São necessários privilégios de administrador.",
    L"Não foi possível devolver o disco ao Windows:\n"
        L"%s",
    L"Disco ejetado com segurança",
    L"O Windows não liberou o disco: algum programa ainda o está usando. Feche-o e tente novamente.",
    L"Não foi possível instalar %s em %s:\n"
        L"%s",
    L"Volume conectado em %s",
    L"Montado como somente leitura com o driver ntfs antigo (o kernel não tem ntfs3)",
    L"Erro de montagem: %s",
    L"A pasta %s no WSL não está vazia, e o volume esconderia os arquivos dela. Escolha outro ponto de montagem em \"Mais opções\".",
    L"código de saída %d",
    L"O WSL não respondeu a tempo",
    L"Erro do cryptsetup: %s",
    L"Grupo de volumes LVM não encontrado",
    L"Nenhum volume lógico encontrado",
    L"Montados %d de %d volumes lógicos",
    L"O volume %s está em uso. Feche os arquivos e janelas abertos a partir dele e tente novamente.\n\n"
        L"O disco ainda está conectado, não o remova.",
    L"O volume foi desmontado, mas o contêiner dele ainda está aberto:\n"
        L"%s",
    L"Volume desconectado",
    L"Arquivo VHDX não encontrado: %s",
    L"Falha no wsl --shutdown",
    L"Falha ao criar o arquivo de script temporário",
    L"O diskpart não conseguiu compactar a imagem:\n"
        L"%s",
    L"VHDX compactado: %s → %s (economia de %s)",
};
