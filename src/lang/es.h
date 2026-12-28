// Español. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kEs[] = {
    // window
    L"Discos",
    L"Actualizar",
    L"Compactar imagen WSL",
    L"Configuración",
    L"Registro",
    L"Copiar",

    // disk and volume rows
    L"Conectar",
    L"Desconectar",
    L"Abrir",
    L"Expulsar",
    L"Partición %d, %s",
    L"Disco completo, %s",
    L"Cifrado, la contraseña se pide al conectar",
    L"Unidad %s: en Windows",
    L"Conectado en %s",
    L"Conectado en %s, solo lectura",
    L"Particiones de servicio: %d",
    L"El disco del sistema está oculto, no se puede conectar",
    L"Conecta un disco y aparecerá aquí",
    L"Conectados antes",

    // connect options
    L"Solo lectura",
    L"Abrir en el Explorador",
    L"Más opciones",
    L"Tipo de volumen:",
    L"Auto",
    L"Punto de montaje:",
    L"automático",
    L"Distribución:",

    // settings window
    L"Configuración de wslpm",
    L"Idioma",
    L"Tema",
    L"Del sistema",
    L"Oscuro",
    L"Claro",
    L"Acerca de",
    L"Cerrar",

    // status line
    L"Listo",
    L"Actualizando discos...",
    L"Conectando...",
    L"Desconectando...",
    L"Compactando '%s' (%s)...",
    L"Cancelado",
    L"Se recuperaron %d montajes de una sesión anterior",

    // message box titles
    L"Error",
    L"Confirmar",
    L"WSL2 no encontrado",
    L"Contraseña LUKS",
    L"Operación en curso",

    // prompts and messages
    L"No se encontró WSL2 con una distribución de Linux.\n\n"
        L"Instálalo con:  wsl --install\n"
        L"y reinicia esta aplicación.",
    L"Este es el disco del sistema o de arranque. Adjuntarlo a WSL se lo quitaría a Windows\n"
        L"y puede colgar el sistema. El montaje está bloqueado.",
    L"Introduce un punto de montaje válido: una ruta absoluta como /mnt/data, sin espacios, comillas, \"..\" ni barras invertidas.",
    L"El punto de montaje %s ya está en uso",
    L"Introduce la contraseña para abrir el contenedor LUKS:",
    L"Contraseña o clave incorrecta. Inténtalo de nuevo:",
    L"Archivo de clave...",
    L"No se pudo leer el archivo de clave",
    L"Este volumen necesita %s, que falta en %s.\n\n"
        L"¿Instalarlo ahora? Se requiere internet.",
    L"Quedan volúmenes conectados.\n\n"
        L"Sí — desconectarlos y salir\n"
        L"No — dejarlos conectados y salir",
    L"Hay una operación en curso.\n\n"
        L"¿Cerrar la ventana en cuanto termine?",
    L"Desconecta todos los volúmenes primero: la compactación apaga WSL por completo.",
    L"Docker Desktop está en marcha y vive en WSL.\n\n"
        L"La compactación apaga WSL: todos los contenedores se detendrán y Docker puede mantener su imagen ocupada. Es mejor cerrar Docker Desktop primero.\n\n"
        L"¿Detener los contenedores y continuar?",
    L"No se encontraron imágenes WSL.",
    L"Selecciona la imagen WSL a compactar (todas las distribuciones WSL se apagarán):",
    L"Compactar",
    L"Aceptar",
    L"Cancelar",
    L"El disco se adjuntó, pero no se pudo saber con certeza qué dispositivo es dentro de WSL. Desconecta otros discos del mismo tamaño e inténtalo de nuevo.",
    L"No se pudo registrar la clase de ventana",
    L"No se pudo crear la ventana",

    // operation results
    L"Acceso denegado. Se requieren privilegios de administrador.",
    L"No se pudo devolver el disco a Windows:\n"
        L"%s",
    L"Disco expulsado de forma segura",
    L"Windows no soltó el disco: algún programa lo sigue usando. Ciérralo e inténtalo de nuevo.",
    L"No se pudo instalar %s en %s:\n"
        L"%s",
    L"Volumen conectado en %s",
    L"Montado en solo lectura con el controlador ntfs antiguo (el kernel no tiene ntfs3)",
    L"Error de montaje: %s",
    L"código de salida %d",
    L"error de cryptsetup: %s",
    L"No se encontró el grupo de volúmenes LVM",
    L"No se encontraron volúmenes lógicos",
    L"Montados %d de %d volúmenes lógicos",
    L"El volumen %s está en uso. Cierra los archivos y ventanas abiertos desde él e inténtalo de nuevo.\n\n"
        L"El disco sigue conectado, no lo desenchufes.",
    L"El volumen se desmontó, pero su contenedor sigue abierto:\n"
        L"%s",
    L"Volumen desconectado",
    L"No se encontró el archivo VHDX: %s",
    L"wsl --shutdown falló",
    L"No se pudo crear el archivo de script temporal",
    L"diskpart no pudo compactar la imagen:\n"
        L"%s",
    L"VHDX compactado: %s → %s (ahorro %s)",
};
