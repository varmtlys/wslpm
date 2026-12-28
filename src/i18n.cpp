#include "i18n.h"

#include <windows.h>

#include <cstdarg>
#include <vector>

namespace {

enum { kEn, kEs, kRu, kZh, kJa, kKo, kAr, kLangCount };

const wchar_t* const kCodes[] = { L"auto", L"en", L"es", L"ru", L"zh", L"ja", L"ko", L"ar", nullptr };
const wchar_t* const kNames[] = { L"Auto", L"English", L"Español", L"Русский", L"中文", L"日本語", L"한국어",
                                  L"العربية" };

// Rows are in the order of the Str enum. Columns: en, es, ru, zh, ja, ko, ar.
const wchar_t* const kText[S_COUNT][kLangCount] = {
    // ── window ──
    {L"Disks", L"Discos", L"Диски", L"磁盘", L"ディスク", L"디스크", L"الأقراص"},
    {L"Refresh", L"Actualizar", L"Обновить", L"刷新", L"更新", L"새로 고침", L"تحديث"},
    {L"Compact WSL image", L"Compactar imagen WSL", L"Сжать образ WSL", L"压缩 WSL 映像", L"WSL イメージを圧縮",
     L"WSL 이미지 압축", L"ضغط صورة WSL"},
    {L"Settings", L"Configuración", L"Настройки", L"设置", L"設定", L"설정", L"الإعدادات"},
    {L"Log", L"Registro", L"Журнал", L"日志", L"ログ", L"로그", L"السجل"},
    {L"Copy", L"Copiar", L"Копировать", L"复制", L"コピー", L"복사", L"نسخ"},

    // ── disk and volume rows ──
    {L"Connect", L"Conectar", L"Подключить", L"连接", L"接続", L"연결", L"توصيل"},
    {L"Disconnect", L"Desconectar", L"Отключить", L"断开", L"切断", L"연결 해제", L"فصل"},
    {L"Open", L"Abrir", L"Открыть", L"打开", L"開く", L"열기", L"فتح"},
    {L"Eject", L"Expulsar", L"Извлечь", L"弹出", L"取り出し", L"꺼내기", L"إخراج"},
    {L"Partition %d, %s", L"Partición %d, %s", L"Раздел %d, %s", L"分区 %d，%s", L"パーティション %d、%s",
     L"파티션 %d, %s", L"القسم %d، %s"},
    {L"Entire disk, %s", L"Disco completo, %s", L"Весь диск, %s", L"整个磁盘，%s", L"ディスク全体、%s", L"전체 디스크, %s",
     L"القرص بالكامل، %s"},
    {L"Encrypted, the password is asked for when connecting",
     L"Cifrado, la contraseña se pide al conectar", L"Зашифрован, пароль спросим при подключении",
     L"已加密，连接时会询问密码", L"暗号化済み。接続時にパスワードを確認します", L"암호화됨, 연결할 때 암호를 묻습니다",
     L"مشفر، تُطلب كلمة المرور عند التوصيل"},
    {L"Drive %s: in Windows", L"Unidad %s: en Windows", L"Диск %s: в Windows", L"Windows 中的 %s: 盘",
     L"Windows の %s: ドライブ", L"Windows의 %s: 드라이브", L"محرك الأقراص %s: في ويندوز"},
    {L"Connected at %s", L"Conectado en %s", L"Подключён в %s", L"已连接到 %s", L"%s に接続済み", L"%s에 연결됨",
     L"موصول في \u200E%s"},
    {L"Connected at %s, read only", L"Conectado en %s, solo lectura", L"Подключён в %s, только чтение",
     L"已连接到 %s，只读", L"%s に接続済み、読み取り専用", L"%s에 연결됨, 읽기 전용", L"موصول في \u200E%s، للقراءة فقط"},
    {L"Service partitions: %d", L"Particiones de servicio: %d", L"Служебные разделы: %d", L"系统分区：%d",
     L"システム用パーティション: %d", L"시스템용 파티션: %d", L"أقسام الخدمة: %d"},
    {L"The system disk is hidden, it cannot be connected",
     L"El disco del sistema está oculto, no se puede conectar",
     L"Системный диск скрыт, подключать его нельзя", L"系统盘已隐藏，无法连接", L"システムディスクは接続できないため非表示です",
     L"시스템 디스크는 연결할 수 없어 숨겼습니다", L"قرص النظام مخفي، ولا يمكن توصيله"},
    {L"Plug in a disk and it will show up here", L"Conecta un disco y aparecerá aquí",
     L"Подсоедините диск, и он появится здесь", L"插入磁盘后会显示在这里", L"ディスクを接続するとここに表示されます",
     L"디스크를 꽂으면 여기에 표시됩니다", L"أوصل قرصا وسيظهر هنا"},
    {L"Connected earlier", L"Conectados antes", L"Подключено ранее", L"之前已连接", L"以前に接続", L"이전에 연결됨",
     L"موصول سابقا"},

    // ── connect options ──
    {L"Read only", L"Solo lectura", L"Только чтение", L"只读", L"読み取り専用", L"읽기 전용", L"للقراءة فقط"},
    {L"Open in Explorer", L"Abrir en el Explorador", L"Открывать в Проводнике", L"在资源管理器中打开",
     L"エクスプローラーで開く", L"탐색기에서 열기", L"فتح في مستكشف الملفات"},
    {L"More options", L"Más opciones", L"Дополнительно", L"更多选项", L"詳細オプション", L"추가 옵션", L"خيارات إضافية"},
    {L"Volume type:", L"Tipo de volumen:", L"Тип тома:", L"卷类型：", L"ボリュームの種類:", L"볼륨 유형:",
     L"نوع الوحدة:"},
    {L"Auto", L"Auto", L"Авто", L"自动", L"自動", L"자동", L"تلقائي"},
    {L"Mount point:", L"Punto de montaje:", L"Точка монтирования:", L"挂载点：", L"マウントポイント:",
     L"마운트 지점:", L"نقطة التحميل:"},
    {L"automatic", L"automático", L"автоматически", L"自动", L"自動", L"자동", L"تلقائي"},
    {L"Distribution:", L"Distribución:", L"Дистрибутив:", L"发行版：", L"ディストリビューション:", L"배포판:",
     L"التوزيعة:"},

    // ── settings window ──
    {L"wslpm settings", L"Configuración de wslpm", L"Настройки wslpm", L"wslpm 设置", L"wslpm の設定",
     L"wslpm 설정", L"إعدادات wslpm"},
    {L"Language", L"Idioma", L"Язык", L"语言", L"言語", L"언어", L"اللغة"},
    {L"Theme", L"Tema", L"Тема", L"主题", L"テーマ", L"테마", L"السمة"},
    {L"System", L"Del sistema", L"Системная", L"跟随系统", L"システムに従う", L"시스템 설정", L"النظام"},
    {L"Dark", L"Oscuro", L"Тёмная", L"深色", L"ダーク", L"어두운", L"داكن"},
    {L"Light", L"Claro", L"Светлая", L"浅色", L"ライト", L"밝은", L"فاتح"},
    {L"About", L"Acerca de", L"О программе", L"关于", L"バージョン情報", L"정보", L"حول"},
    {L"Close", L"Cerrar", L"Закрыть", L"关闭", L"閉じる", L"닫기", L"إغلاق"},

    // ── status line ──
    {L"Ready", L"Listo", L"Готово", L"就绪", L"準備完了", L"준비됨", L"جاهز"},
    {L"Refreshing disks...", L"Actualizando discos...", L"Обновление списка дисков...", L"正在刷新磁盘…",
     L"ディスクを更新中...", L"디스크 새로 고침 중...", L"جارٍ تحديث الأقراص..."},
    {L"Connecting...", L"Conectando...", L"Подключение...", L"正在连接…", L"接続中...", L"연결 중...",
     L"جارٍ التوصيل..."},
    {L"Disconnecting...", L"Desconectando...", L"Отключение...", L"正在断开…", L"切断中...", L"연결 해제 중...",
     L"جارٍ الفصل..."},
    {L"Compacting '%s' (%s)...", L"Compactando '%s' (%s)...", L"Сжатие '%s' (%s)...", L"正在压缩 '%s'（%s）…",
     L"'%s' (%s) を圧縮中...", L"'%s'(%s) 압축 중...", L"جارٍ ضغط '%s' (%s)..."},
    {L"Cancelled", L"Cancelado", L"Отменено", L"已取消", L"キャンセルしました", L"취소됨", L"تم الإلغاء"},
    {L"Restored %d mount(s) from a previous session", L"Se recuperaron %d montajes de una sesión anterior",
     L"Восстановлено монтирований из прошлого сеанса: %d", L"已恢复上次会话的 %d 个挂载",
     L"前回のセッションから %d 件のマウントを復元しました", L"이전 세션의 마운트 %d개를 복원했습니다",
     L"تم استعادة %d عملية تحميل من جلسة سابقة"},

    // ── message box titles ──
    {L"Error", L"Error", L"Ошибка", L"错误", L"エラー", L"오류", L"خطأ"},
    {L"Confirm", L"Confirmar", L"Подтверждение", L"确认", L"確認", L"확인", L"تأكيد"},
    {L"WSL2 not found", L"WSL2 no encontrado", L"WSL2 не найден", L"未找到 WSL2", L"WSL2 が見つかりません",
     L"WSL2를 찾을 수 없음", L"WSL2 غير موجود"},
    {L"LUKS password", L"Contraseña LUKS", L"Пароль LUKS", L"LUKS 密码", L"LUKS パスワード", L"LUKS 암호",
     L"كلمة مرور LUKS"},
    {L"Operation in progress", L"Operación en curso", L"Операция выполняется", L"操作进行中",
     L"処理を実行中です", L"작업 진행 중", L"عملية قيد التنفيذ"},

    // ── prompts and messages ──
    {L"WSL2 with a Linux distribution was not found.\n\nInstall it with:  wsl --install\nthen restart this application.",
     L"No se encontró WSL2 con una distribución de Linux.\n\nInstálalo con:  wsl --install\ny reinicia esta aplicación.",
     L"Не найден WSL2 с дистрибутивом Linux.\n\nУстановите его командой:  wsl --install\nи перезапустите программу.",
     L"未找到带有 Linux 发行版的 WSL2。\n\n请使用  wsl --install  安装，\n然后重新启动本程序。",
     L"Linux ディストリビューションを含む WSL2 が見つかりません。\n\nwsl --install で導入してから、\nこのアプリを再起動してください。",
     L"Linux 배포판이 있는 WSL2를 찾을 수 없습니다.\n\nwsl --install 로 설치한 뒤\n이 앱을 다시 시작하세요.",
     L"لم يتم العثور على WSL2 مع توزيعة لينكس.\n\nثبته بالأمر:  wsl --install\nثم أعد تشغيل هذا التطبيق."},
    {L"This is a system or boot disk. Attaching it to WSL would take it away from Windows\n"
     L"and can crash the system. Mounting is blocked.",
     L"Este es el disco del sistema o de arranque. Adjuntarlo a WSL se lo quitaría a Windows\n"
     L"y puede colgar el sistema. El montaje está bloqueado.",
     L"Это системный или загрузочный диск. Подключение к WSL отберёт его у Windows\n"
     L"и может обрушить систему. Монтирование заблокировано.",
     L"这是系统盘或引导盘。将其挂载到 WSL 会使 Windows 失去该磁盘，\n可能导致系统崩溃。已阻止挂载。",
     L"これはシステムまたはブートディスクです。WSL に接続すると Windows から切り離され、\n"
     L"システムが停止する恐れがあります。マウントを禁止しました。",
     L"시스템 또는 부팅 디스크입니다. WSL에 연결하면 Windows에서 분리되어\n"
     L"시스템이 중단될 수 있습니다. 마운트를 차단했습니다.",
     L"هذا قرص النظام أو الإقلاع. ربطه بـ WSL يسحبه من ويندوز\nوقد يعطل النظام. تم منع التحميل."},
    {L"Enter a valid mount point: an absolute path like /mnt/data, without spaces, quotes, \"..\" or backslashes.",
     L"Introduce un punto de montaje válido: una ruta absoluta como /mnt/data, sin espacios, comillas, \"..\" ni barras invertidas.",
     L"Введите корректную точку монтирования: абсолютный путь вида /mnt/data, без пробелов, кавычек, \"..\" и обратных слэшей.",
     L"请输入有效的挂载点：形如 /mnt/data 的绝对路径，不能包含空格、引号、\"..\" 或反斜杠。",
     L"有効なマウントポイントを入力してください: /mnt/data のような絶対パスで、空白、引用符、\"..\"、円記号は使えません。",
     L"올바른 마운트 지점을 입력하세요: /mnt/data 같은 절대 경로이며 공백, 따옴표, \"..\", 백슬래시는 쓸 수 없습니다.",
     L"أدخل نقطة تحميل صحيحة: مسار مطلق مثل /mnt/data بدون مسافات أو علامات اقتباس أو \"..\" أو شرطات مائلة عكسية."},
    {L"Mount point %s is already in use", L"El punto de montaje %s ya está en uso",
     L"Точка монтирования %s уже занята", L"挂载点 %s 已被使用", L"マウントポイント %s は使用中です",
     L"마운트 지점 %s은(는) 이미 사용 중입니다", L"نقطة التحميل %s مستخدمة بالفعل"},
    {L"Enter the password to unlock the LUKS container:",
     L"Introduce la contraseña para abrir el contenedor LUKS:",
     L"Введите пароль для разблокировки LUKS-контейнера:", L"请输入解锁 LUKS 容器的密码：",
     L"LUKS コンテナを解除するパスワードを入力してください:", L"LUKS 컨테이너를 열 암호를 입력하세요:",
     L"أدخل كلمة المرور لفتح حاوية LUKS:"},
    {L"Wrong password or key. Try again:", L"Contraseña o clave incorrecta. Inténtalo de nuevo:",
     L"Неверный пароль или ключ. Попробуйте ещё раз:", L"密码或密钥错误。请重试：", L"パスワードまたはキーが違います。もう一度入力してください:",
     L"암호 또는 키가 올바르지 않습니다. 다시 시도하세요:", L"كلمة مرور أو مفتاح خاطئ. حاول مرة أخرى:"},
    {L"Key file...", L"Archivo de clave...", L"Файл-ключ...", L"密钥文件…", L"キーファイル...", L"키 파일...",
     L"ملف مفتاح..."},
    {L"Could not read the key file", L"No se pudo leer el archivo de clave",
     L"Не удалось прочитать файл-ключ", L"无法读取密钥文件", L"キーファイルを読み込めません", L"키 파일을 읽을 수 없습니다",
     L"تعذرت قراءة ملف المفتاح"},
    {L"This volume needs %s, which is missing in %s.\n\nInstall it now? The internet is required.",
     L"Este volumen necesita %s, que falta en %s.\n\n¿Instalarlo ahora? Se requiere internet.",
     L"Для этого тома нужен пакет %s, а в %s его нет.\n\nУстановить сейчас? Потребуется интернет.",
     L"此卷需要 %s，但 %s 中没有。\n\n现在安装吗？需要联网。",
     L"このボリュームには %s が必要ですが、%s にありません。\n\n今すぐインストールしますか? インターネット接続が必要です。",
     L"이 볼륨에는 %s이(가) 필요하지만 %s에 없습니다.\n\n지금 설치할까요? 인터넷 연결이 필요합니다.",
     L"تحتاج هذه الوحدة إلى %s وهو غير موجود في %s.\n\nهل تريد تثبيته الآن؟ يلزم اتصال بالإنترنت."},
    {L"Some volumes are still connected.\n\nYes — disconnect them and exit\nNo — leave them connected and exit",
     L"Quedan volúmenes conectados.\n\nSí — desconectarlos y salir\nNo — dejarlos conectados y salir",
     L"Есть подключённые тома.\n\nДа — отключить их и выйти\nНет — оставить подключёнными и выйти",
     L"仍有已连接的卷。\n\n是 — 断开后退出\n否 — 保持连接并退出", L"接続中のボリュームがあります。\n\nはい — 切断して終了\nいいえ — 接続したまま終了",
     L"연결된 볼륨이 있습니다.\n\n예 — 연결을 해제하고 종료\n아니요 — 연결된 채로 종료",
     L"ما زالت هناك وحدات موصولة.\n\nنعم — فصلها والخروج\nلا — إبقاؤها موصولة والخروج"},
    {L"An operation is still running.\n\nClose the window as soon as it finishes?",
     L"Hay una operación en curso.\n\n¿Cerrar la ventana en cuanto termine?",
     L"Операция ещё выполняется.\n\nЗакрыть окно, как только она закончится?", L"操作仍在进行。\n\n完成后立即关闭窗口吗？",
     L"処理がまだ実行中です。\n\n完了したらウィンドウを閉じますか?", L"작업이 아직 진행 중입니다.\n\n끝나는 대로 창을 닫을까요?",
     L"ما زالت هناك عملية قيد التنفيذ.\n\nهل تُغلق النافذة فور انتهائها؟"},
    {L"Disconnect all volumes first: compaction shuts down WSL entirely.",
     L"Desconecta todos los volúmenes primero: la compactación apaga WSL por completo.",
     L"Сначала отключите все тома: сжатие полностью выключает WSL.", L"请先断开所有卷：压缩会完全关闭 WSL。",
     L"先にすべてのボリュームを切断してください。圧縮は WSL を完全に停止します。", L"먼저 모든 볼륨의 연결을 해제하세요. 압축은 WSL을 완전히 종료합니다.",
     L"افصل كل الوحدات أولا: الضغط يوقف WSL بالكامل."},
    {L"Docker Desktop is running, and it lives in WSL.\n\nCompaction shuts WSL down: every container will stop, and Docker may keep its image busy. It is better to quit Docker Desktop first.\n\nStop the containers and continue?",
     L"Docker Desktop está en marcha y vive en WSL.\n\nLa compactación apaga WSL: todos los contenedores se detendrán y Docker puede mantener su imagen ocupada. Es mejor cerrar Docker Desktop primero.\n\n¿Detener los contenedores y continuar?",
     L"Сейчас работает Docker Desktop, а он находится в WSL.\n\nСжатие выключает WSL: все контейнеры остановятся, а образ Docker может остаться занят. Лучше сначала выйти из Docker Desktop.\n\nОстановить контейнеры и продолжить?",
     L"Docker Desktop 正在运行，而它位于 WSL 中。\n\n压缩会关闭 WSL：所有容器都会停止，Docker 也可能继续占用其映像。最好先退出 Docker Desktop。\n\n要停止容器并继续吗？",
     L"Docker Desktop が WSL 上で動作しています。\n\n圧縮は WSL を停止するため、すべてのコンテナーが止まり、Docker のイメージが使用中のままになることがあります。先に Docker Desktop を終了することをお勧めします。\n\nコンテナーを停止して続行しますか?",
     L"Docker Desktop이 WSL에서 실행 중입니다.\n\n압축은 WSL을 종료하므로 모든 컨테이너가 중지되고 Docker 이미지가 계속 사용 중일 수 있습니다. 먼저 Docker Desktop을 종료하는 것이 좋습니다.\n\n컨테이너를 중지하고 계속할까요?",
     L"Docker Desktop قيد التشغيل وهو داخل WSL.\n\nالضغط يوقف WSL: ستتوقف كل الحاويات وقد تبقى صورة Docker مشغولة. من الأفضل إغلاق Docker Desktop أولا.\n\nهل تريد إيقاف الحاويات والمتابعة؟"},
    {L"No WSL images found.", L"No se encontraron imágenes WSL.", L"Образы WSL не найдены.",
     L"未找到 WSL 映像。", L"WSL イメージが見つかりません。", L"WSL 이미지를 찾을 수 없습니다.", L"لم يتم العثور على صور WSL."},
    {L"Select a WSL image to compact (all WSL distributions will be shut down):",
     L"Selecciona la imagen WSL a compactar (todas las distribuciones WSL se apagarán):",
     L"Выберите образ WSL для сжатия (все дистрибутивы WSL будут остановлены):",
     L"选择要压缩的 WSL 映像（所有 WSL 发行版都会被关闭）：",
     L"圧縮する WSL イメージを選択してください (すべての WSL ディストリビューションが停止します):",
     L"압축할 WSL 이미지를 선택하세요 (모든 WSL 배포판이 종료됩니다):",
     L"اختر صورة WSL للضغط (سيتم إيقاف كل توزيعات WSL):"},
    {L"Compact", L"Compactar", L"Сжать", L"压缩", L"圧縮", L"압축", L"ضغط"},
    {L"OK", L"Aceptar", L"ОК", L"确定", L"OK", L"확인", L"موافق"},
    {L"Cancel", L"Cancelar", L"Отмена", L"取消", L"キャンセル", L"취소", L"إلغاء"},
    {L"The disk was attached, but it could not be told for sure which device it is inside WSL. Unplug other disks of the same size and try again.",
     L"El disco se adjuntó, pero no se pudo saber con certeza qué dispositivo es dentro de WSL. Desconecta otros discos del mismo tamaño e inténtalo de nuevo.",
     L"Диск подключён, но не удалось точно определить, какое это устройство внутри WSL. Отсоедините другие диски такого же размера и повторите попытку.",
     L"磁盘已挂接，但无法确定它在 WSL 中对应哪个设备。请拔下其他相同容量的磁盘后重试。",
     L"ディスクは接続されましたが、WSL 内のどのデバイスか特定できません。同じ容量の他のディスクを外して、やり直してください。",
     L"디스크는 연결되었지만 WSL 안에서 어떤 장치인지 확실히 알 수 없습니다. 같은 크기의 다른 디스크를 분리하고 다시 시도하세요.",
     L"تم ربط القرص لكن تعذر تحديد جهازه داخل WSL بدقة. افصل الأقراص الأخرى ذات الحجم نفسه وحاول مرة أخرى."},
    {L"Failed to register the window class", L"No se pudo registrar la clase de ventana",
     L"Не удалось зарегистрировать класс окна", L"无法注册窗口类", L"ウィンドウクラスを登録できません",
     L"창 클래스를 등록할 수 없습니다", L"تعذر تسجيل صنف النافذة"},
    {L"Failed to create the window", L"No se pudo crear la ventana", L"Не удалось создать окно",
     L"无法创建窗口", L"ウィンドウを作成できません", L"창을 만들 수 없습니다", L"تعذر إنشاء النافذة"},

    // ── operation results ──
    {L"Access denied. Administrator privileges are required.",
     L"Acceso denegado. Se requieren privilegios de administrador.",
     L"Отказано в доступе. Требуются права администратора.", L"访问被拒绝。需要管理员权限。",
     L"アクセスが拒否されました。管理者権限が必要です。", L"액세스가 거부되었습니다. 관리자 권한이 필요합니다.",
     L"تم رفض الوصول. مطلوب صلاحيات المسؤول."},
    {L"The disk could not be given back to Windows:\n%s", L"No se pudo devolver el disco a Windows:\n%s",
     L"Не удалось вернуть диск в Windows:\n%s", L"无法将磁盘交还给 Windows：\n%s", L"ディスクを Windows に戻せませんでした:\n%s",
     L"디스크를 Windows로 되돌릴 수 없습니다:\n%s", L"تعذرت إعادة القرص إلى ويندوز:\n%s"},
    {L"Disk safely ejected", L"Disco expulsado de forma segura", L"Диск безопасно извлечён",
     L"磁盘已安全弹出", L"ディスクを安全に取り出しました", L"디스크를 안전하게 꺼냈습니다",
     L"تم إخراج القرص بأمان"},
    {L"Windows did not let the disk go: some program is still using it. Close it and try again.",
     L"Windows no soltó el disco: algún programa lo sigue usando. Ciérralo e inténtalo de nuevo.",
     L"Windows не отпускает диск: его ещё использует какая-то программа. Закройте её и повторите попытку.",
     L"Windows 未释放磁盘：仍有程序在使用它。请关闭后重试。", L"Windows がディスクを解放しませんでした。使用中のプログラムを閉じて、やり直してください。",
     L"Windows가 디스크를 놓아주지 않았습니다. 사용 중인 프로그램을 닫고 다시 시도하세요.",
     L"لم يحرر ويندوز القرص: ما زال برنامج يستخدمه. أغلقه وحاول مرة أخرى."},
    {L"Could not install %s in %s:\n%s", L"No se pudo instalar %s en %s:\n%s",
     L"Не удалось установить %s в %s:\n%s", L"无法安装 %s（%s）：\n%s", L"%s を %s にインストールできません:\n%s",
     L"%s을(를) %s에 설치할 수 없습니다:\n%s", L"تعذر تثبيت %s في %s:\n%s"},
    {L"Volume connected at %s", L"Volumen conectado en %s", L"Том подключён в %s", L"卷已连接到 %s",
     L"ボリュームを %s に接続しました", L"볼륨을 %s에 연결했습니다", L"تم توصيل الوحدة في \u200E%s"},
    {L"Mounted read-only with the legacy ntfs driver (the kernel has no ntfs3)",
     L"Montado en solo lectura con el controlador ntfs antiguo (el kernel no tiene ntfs3)",
     L"Смонтировано только для чтения старым драйвером ntfs (в ядре нет ntfs3)",
     L"已用旧版 ntfs 驱动以只读方式挂载（内核没有 ntfs3）",
     L"旧 ntfs ドライバで読み取り専用にマウントしました (カーネルに ntfs3 がありません)",
     L"구형 ntfs 드라이버로 읽기 전용 마운트했습니다 (커널에 ntfs3 없음)",
     L"تم التحميل للقراءة فقط بمشغل ntfs القديم (النواة بلا ntfs3)"},
    {L"Mount error: %s", L"Error de montaje: %s", L"Ошибка монтирования: %s", L"挂载错误：%s",
     L"マウントエラー: %s", L"마운트 오류: %s", L"خطأ في التحميل: %s"},
    {L"exit code %d", L"código de salida %d", L"код возврата %d", L"退出码 %d", L"終了コード %d",
     L"종료 코드 %d", L"رمز الخروج %d"},
    {L"cryptsetup error: %s", L"error de cryptsetup: %s", L"ошибка cryptsetup: %s", L"cryptsetup 错误：%s",
     L"cryptsetup エラー: %s", L"cryptsetup 오류: %s", L"خطأ cryptsetup: %s"},
    {L"LVM volume group not found", L"No se encontró el grupo de volúmenes LVM",
     L"Группа томов LVM не найдена", L"未找到 LVM 卷组", L"LVM のボリュームグループが見つかりません",
     L"LVM 볼륨 그룹을 찾을 수 없습니다", L"لم يتم العثور على مجموعة وحدات LVM"},
    {L"No logical volumes found", L"No se encontraron volúmenes lógicos", L"Логические тома не найдены",
     L"未找到逻辑卷", L"論理ボリュームが見つかりません", L"논리 볼륨을 찾을 수 없습니다",
     L"لم يتم العثور على وحدات منطقية"},
    {L"Mounted %d of %d logical volumes", L"Montados %d de %d volúmenes lógicos",
     L"Смонтировано %d из %d логических томов", L"已挂载 %d / %d 个逻辑卷",
     L"%d / %d 個の論理ボリュームをマウントしました", L"논리 볼륨 %d/%d개를 마운트했습니다",
     L"تم تحميل %d من %d وحدة منطقية"},
    {L"The volume %s is in use. Close the files and windows opened from it and try again.\n\nThe disk is still connected, do not unplug it.",
     L"El volumen %s está en uso. Cierra los archivos y ventanas abiertos desde él e inténtalo de nuevo.\n\nEl disco sigue conectado, no lo desenchufes.",
     L"Том %s занят. Закройте открытые с него файлы и окна и повторите попытку.\n\nДиск ещё подключён, не отсоединяйте его.",
     L"卷 %s 正在使用。请关闭从中打开的文件和窗口后重试。\n\n磁盘仍处于连接状态，请勿拔出。",
     L"ボリューム %s は使用中です。そこから開いたファイルとウィンドウを閉じて、やり直してください。\n\nディスクはまだ接続中です。取り外さないでください。",
     L"볼륨 %s이(가) 사용 중입니다. 여기서 연 파일과 창을 닫고 다시 시도하세요.\n\n디스크가 아직 연결되어 있으니 뽑지 마세요.",
     L"الوحدة %s قيد الاستخدام. أغلق الملفات والنوافذ المفتوحة منها وحاول مرة أخرى.\n\nالقرص ما زال موصولا، لا تفصله."},
    {L"The volume was unmounted, but its container is still open:\n%s",
     L"El volumen se desmontó, pero su contenedor sigue abierto:\n%s",
     L"Том отмонтирован, но контейнер на диске остался открыт:\n%s", L"卷已卸载，但其容器仍处于打开状态：\n%s",
     L"アンマウントしましたが、コンテナーが開いたままです:\n%s", L"볼륨은 해제했지만 컨테이너가 아직 열려 있습니다:\n%s",
     L"تم إلغاء تحميل الوحدة لكن حاويتها ما زالت مفتوحة:\n%s"},
    {L"Volume disconnected", L"Volumen desconectado", L"Том отключён", L"卷已断开", L"ボリュームを切断しました",
     L"볼륨 연결을 해제했습니다", L"تم فصل الوحدة"},
    {L"VHDX file not found: %s", L"No se encontró el archivo VHDX: %s", L"Файл VHDX не найден: %s",
     L"未找到 VHDX 文件：%s", L"VHDX ファイルが見つかりません: %s", L"VHDX 파일을 찾을 수 없습니다: %s",
     L"ملف VHDX غير موجود: %s"},
    {L"wsl --shutdown failed", L"wsl --shutdown falló", L"Команда wsl --shutdown не выполнена",
     L"wsl --shutdown 失败", L"wsl --shutdown に失敗しました", L"wsl --shutdown 실패",
     L"فشل الأمر wsl --shutdown"},
    {L"Failed to create the temporary script file", L"No se pudo crear el archivo de script temporal",
     L"Не удалось создать временный файл скрипта", L"无法创建临时脚本文件",
     L"一時スクリプトファイルを作成できません", L"임시 스크립트 파일을 만들 수 없습니다",
     L"تعذر إنشاء ملف السكربت المؤقت"},
    {L"diskpart could not compact the image:\n%s", L"diskpart no pudo compactar la imagen:\n%s",
     L"diskpart не смог сжать образ:\n%s", L"diskpart 无法压缩映像：\n%s", L"diskpart がイメージを圧縮できませんでした:\n%s",
     L"diskpart가 이미지를 압축하지 못했습니다:\n%s", L"تعذر على diskpart ضغط الصورة:\n%s"},
    {L"VHDX compacted: %s → %s (saved %s)", L"VHDX compactado: %s → %s (ahorro %s)",
     L"VHDX сжат: %s → %s (освобождено %s)", L"VHDX 已压缩：%s → %s（节省 %s）",
     L"VHDX を圧縮しました: %s → %s (%s 削減)", L"VHDX 압축 완료: %s → %s (%s 절약)",
     L"تم ضغط VHDX: %s → %s (توفير %s)"},
};

int g_lang = kEn;
std::wstring g_code = L"auto";

int fromSystem() {
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
    case LANG_SPANISH:  return kEs;
    case LANG_RUSSIAN:  return kRu;
    case LANG_CHINESE:  return kZh;
    case LANG_JAPANESE: return kJa;
    case LANG_KOREAN:   return kKo;
    case LANG_ARABIC:   return kAr;
    default:            return kEn;
    }
}

}  // namespace

void setLanguage(const std::wstring& code) {
    for (int i = 1; kCodes[i]; ++i) {
        if (code == kCodes[i]) {
            g_lang = i - 1;  // kCodes[0] is "auto"
            g_code = code;
            return;
        }
    }
    g_lang = fromSystem();
    g_code = L"auto";
}

const std::wstring& language() { return g_code; }

const wchar_t* tr(Str id) {
    if (id < 0 || id >= S_COUNT) return L"";
    const wchar_t* s = kText[id][g_lang];
    if (!s) s = kText[id][kEn];
    return s ? s : L"";  // a row missing from the table must not crash the app
}

bool rtl() { return g_lang == kAr; }

const wchar_t* const* languageCodes() { return kCodes; }

const wchar_t* languageName(size_t index) {
    return index < sizeof(kNames) / sizeof(kNames[0]) ? kNames[index] : L"";
}

std::wstring trf(Str id, ...) {
    const wchar_t* fmt = tr(id);
    va_list ap;
    va_start(ap, id);
    const int n = _vscwprintf(fmt, ap);
    va_end(ap);
    if (n < 0) return fmt;
    std::vector<wchar_t> buf((size_t)n + 1);
    va_start(ap, id);
    vswprintf_s(buf.data(), buf.size(), fmt, ap);
    va_end(ap);
    return buf.data();
}
