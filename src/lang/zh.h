// 中文. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kZh[] = {
    // window
    L"磁盘",
    L"刷新",
    L"压缩 WSL 映像",
    L"设置",
    L"日志",
    L"复制",

    // disk and volume rows
    L"连接",
    L"断开",
    L"打开",
    L"弹出",
    L"分区 %d，%s",
    L"整个磁盘，%s",
    L"已加密，连接时会询问密码",
    L"Windows 中的 %s: 盘",
    L"已连接到 %s",
    L"已连接到 %s，只读",
    L"系统分区：%d",
    L"系统盘已隐藏，无法连接",
    L"插入磁盘后会显示在这里",
    L"之前已连接",

    // connect options
    L"只读",
    L"在资源管理器中打开",
    L"更多选项",
    L"卷类型：",
    L"自动",
    L"挂载点：",
    L"自动",
    L"发行版：",

    // settings window
    L"wslpm 设置",
    L"语言",
    L"主题",
    L"跟随系统",
    L"深色",
    L"浅色",
    L"关于",
    L"关闭",

    // status line
    L"就绪",
    L"正在刷新磁盘…",
    L"正在连接…",
    L"正在断开…",
    L"正在压缩 '%s'（%s）…",
    L"已取消",
    L"已恢复上次会话的 %d 个挂载",

    // message box titles
    L"错误",
    L"确认",
    L"未找到 WSL2",
    L"LUKS 密码",
    L"操作进行中",

    // prompts and messages
    L"未找到带有 Linux 发行版的 WSL2。\n\n"
        L"请使用  wsl --install  安装，\n"
        L"然后重新启动本程序。",
    L"这是系统盘或引导盘。将其挂载到 WSL 会使 Windows 失去该磁盘，\n"
        L"可能导致系统崩溃。已阻止挂载。",
    L"请输入有效的挂载点：形如 /mnt/data 的绝对路径，不能包含空格、引号、\"..\" 或反斜杠。",
    L"挂载点 %s 已被使用",
    L"请输入解锁 LUKS 容器的密码：",
    L"密码或密钥错误。请重试：",
    L"密钥文件…",
    L"无法读取密钥文件",
    L"此卷需要 %s，但 %s 中没有。\n\n"
        L"现在安装吗？需要联网。",
    L"仍有已连接的卷。\n\n"
        L"是 — 断开后退出\n"
        L"否 — 保持连接并退出",
    L"操作仍在进行。\n\n"
        L"完成后立即关闭窗口吗？",
    L"请先断开所有卷：压缩会完全关闭 WSL。",
    L"Docker Desktop 正在运行，而它位于 WSL 中。\n\n"
        L"压缩会关闭 WSL：所有容器都会停止，Docker 也可能继续占用其映像。最好先退出 Docker Desktop。\n\n"
        L"要停止容器并继续吗？",
    L"未找到 WSL 映像。",
    L"选择要压缩的 WSL 映像（所有 WSL 发行版都会被关闭）：",
    L"压缩",
    L"确定",
    L"取消",
    L"磁盘已挂接，但无法确定它在 WSL 中对应哪个设备。请拔下其他相同容量的磁盘后重试。",
    L"无法注册窗口类",
    L"无法创建窗口",

    // operation results
    L"访问被拒绝。需要管理员权限。",
    L"无法将磁盘交还给 Windows：\n"
        L"%s",
    L"磁盘已安全弹出",
    L"Windows 未释放磁盘：仍有程序在使用它。请关闭后重试。",
    L"无法安装 %s（%s）：\n"
        L"%s",
    L"卷已连接到 %s",
    L"已用旧版 ntfs 驱动以只读方式挂载（内核没有 ntfs3）",
    L"挂载错误：%s",
    L"退出码 %d",
    L"cryptsetup 错误：%s",
    L"未找到 LVM 卷组",
    L"未找到逻辑卷",
    L"已挂载 %d / %d 个逻辑卷",
    L"卷 %s 正在使用。请关闭从中打开的文件和窗口后重试。\n\n"
        L"磁盘仍处于连接状态，请勿拔出。",
    L"卷已卸载，但其容器仍处于打开状态：\n"
        L"%s",
    L"卷已断开",
    L"未找到 VHDX 文件：%s",
    L"wsl --shutdown 失败",
    L"无法创建临时脚本文件",
    L"diskpart 无法压缩映像：\n"
        L"%s",
    L"VHDX 已压缩：%s → %s（节省 %s）",
};
