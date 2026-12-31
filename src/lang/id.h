// Bahasa Indonesia. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kId[] = {
    // window
    L"Disk",
    L"Segarkan",
    L"Padatkan image WSL",
    L"Pengaturan",
    L"Log",
    L"Salin",

    // disk and volume rows
    L"Hubungkan",
    L"Putuskan",
    L"Buka",
    L"Keluarkan",
    L"Partisi %d, %s",
    L"Seluruh disk, %s",
    L"Terenkripsi, kata sandi diminta saat menghubungkan",
    L"Drive %s: di Windows",
    L"Terhubung di %s",
    L"Terhubung di %s, hanya baca",
    L"Partisi layanan: %d",
    L"Disk sistem disembunyikan, tidak dapat dihubungkan",
    L"Colokkan disk dan disk akan muncul di sini",
    L"Terhubung sebelumnya",

    // connect options
    L"Hanya baca",
    L"Buka di Explorer",
    L"Opsi lainnya",
    L"Jenis volume:",
    L"Otomatis",
    L"Titik mount:",
    L"otomatis",
    L"Distribusi:",

    // connection wizard
    L"Panduan koneksi",
    L"Langkah %d dari 3",
    L"Disk mana yang ingin Anda buka?",
    L"Disk Anda tidak ada di daftar? Colokkan dan disk akan muncul di sini dengan sendirinya.",
    L"Di partisi mana file Anda berada?",
    L"Jika tidak yakin, biarkan yang sudah dipilih.",
    L"Apa yang ingin Anda lakukan dengan file?",
    L"Melihat dan menyalin",
    L"Aman: tidak ada yang berubah di disk",
    L"Melihat, menyalin, dan mengubah",
    L"Jika Anda perlu menyimpan atau menghapus file di disk ini",
    L"Ini bisa memakan waktu beberapa menit. Jika partisi terenkripsi, kata sandi akan diminta.",
    L"Selesai, file Anda siap",
    L"Tekan \"%s\" untuk melihat file.",
    L"Setelah selesai, kembali ke sini dan tekan \"%s\". Cabut disk hanya setelah itu.",
    L"Lanjut",
    L"Kembali",

    // settings window
    L"Pengaturan wslpm",
    L"Bahasa",
    L"Tema",
    L"Sistem",
    L"Gelap",
    L"Terang",
    L"Tentang",
    L"Tutup",

    // status line
    L"Siap",
    L"Menyegarkan disk...",
    L"Menghubungkan...",
    L"Memutuskan...",
    L"Memadatkan '%s' (%s)...",
    L"Dibatalkan",
    L"Mount yang dipulihkan dari sesi sebelumnya: %d",
    L"Daftar disk tidak dapat dibaca. Tekan \"Segarkan\" untuk mencoba lagi",

    // message box titles
    L"Kesalahan",
    L"Konfirmasi",
    L"WSL2 tidak ditemukan",
    L"Kata sandi LUKS",
    L"Operasi sedang berjalan",

    // prompts and messages
    L"WSL2 dengan distribusi Linux tidak ditemukan.\n\n"
        L"Instal dengan:  wsl --install\n"
        L"lalu mulai ulang aplikasi ini.",
    L"Ini adalah disk sistem atau boot. Memasangnya ke WSL akan mengambilnya dari Windows\n"
        L"dan dapat membuat sistem macet. Pemasangan diblokir.",
    L"Masukkan titik mount yang valid: jalur absolut seperti /mnt/data, tanpa spasi, tanda kutip, \"..\" atau garis miring terbalik.",
    L"Titik mount %s sudah digunakan",
    L"Masukkan kata sandi untuk membuka kontainer LUKS:",
    L"Kata sandi atau kunci salah. Coba lagi:",
    L"Tampilkan kata sandi",
    L"File kunci...",
    L"Tidak dapat membaca file kunci",
    L"Volume ini memerlukan %s, yang tidak ada di %s.\n\n"
        L"Instal sekarang? Diperlukan internet.",
    L"Windows memakai disk ini: %s.\n\n"
        L"Seluruh disk berpindah ke WSL, dan drive ini hilang dari Windows sampai volume diputuskan.\n\n"
        L"Lanjutkan?",
    L"Beberapa volume masih terhubung.\n\n"
        L"Ya — putuskan lalu keluar\n"
        L"Tidak — biarkan terhubung lalu keluar",
    L"Operasi masih berjalan.\n\n"
        L"Tutup jendela segera setelah selesai?",
    L"Ada volume yang terhubung untuk penulisan. Putuskan terlebih dahulu, atau data bisa hilang.",
    L"Putuskan semua volume terlebih dahulu: pemadatan mematikan WSL sepenuhnya.",
    L"Docker Desktop sedang berjalan dan berada di dalam WSL.\n\n"
        L"Pemadatan mematikan WSL: semua kontainer akan berhenti dan Docker mungkin masih memakai image-nya. Sebaiknya keluar dari Docker Desktop terlebih dahulu.\n\n"
        L"Hentikan kontainer dan lanjutkan?",
    L"Tidak ada image WSL yang ditemukan.",
    L"Image ini adalah file sparse: WSL sendiri mengembalikan ruang kosong ke Windows, dan diskpart tidak dapat memadatkannya.",
    L"Pilih image WSL yang akan dipadatkan (semua distribusi WSL akan dimatikan):",
    L"Padatkan",
    L"OK",
    L"Batal",
    L"Disk sudah terpasang, tetapi tidak dapat dipastikan perangkat mana di dalam WSL. Cabut disk lain yang berukuran sama lalu coba lagi.",
    L"Gagal mendaftarkan kelas jendela",
    L"Gagal membuat jendela",

    // operation results
    L"Akses ditolak. Diperlukan hak administrator.",
    L"Disk tidak dapat dikembalikan ke Windows:\n"
        L"%s",
    L"Disk dikeluarkan dengan aman",
    L"Windows tidak melepaskan disk: ada program yang masih memakainya. Tutup program itu lalu coba lagi.",
    L"Tidak dapat menginstal %s di %s:\n"
        L"%s",
    L"Volume terhubung di %s",
    L"Dipasang hanya baca dengan driver ntfs lama (kernel tidak memiliki ntfs3)",
    L"Kesalahan mount: %s",
    L"Folder %s di WSL tidak kosong, dan volume akan menutupi file di dalamnya. Pilih titik mount lain di \"Opsi lainnya\".",
    L"kode keluar %d",
    L"WSL tidak menjawab tepat waktu",
    L"Kesalahan cryptsetup: %s",
    L"Grup volume LVM tidak ditemukan",
    L"Tidak ada volume logis yang ditemukan",
    L"Terpasang %d dari %d volume logis",
    L"Volume %s sedang digunakan. Tutup file dan jendela yang dibuka darinya lalu coba lagi.\n\n"
        L"Disk masih terhubung, jangan dicabut.",
    L"Volume sudah dilepas, tetapi kontainernya masih terbuka:\n"
        L"%s",
    L"Volume diputuskan",
    L"File VHDX tidak ditemukan: %s",
    L"wsl --shutdown gagal",
    L"Gagal membuat file skrip sementara",
    L"diskpart tidak dapat memadatkan image:\n"
        L"%s",
    L"VHDX dipadatkan: %s → %s (hemat %s)",
};
