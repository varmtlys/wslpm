// Türkçe. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kTr[] = {
    // window
    L"Diskler",
    L"Yenile",
    L"WSL imajını sıkıştır",
    L"Ayarlar",
    L"Günlük",
    L"Kopyala",

    // disk and volume rows
    L"Bağla",
    L"Bağlantıyı kes",
    L"Aç",
    L"Çıkar",
    L"Bölüm %d, %s",
    L"Diskin tamamı, %s",
    L"Şifreli, parola bağlanırken sorulur",
    L"Windows'ta %s: sürücüsü",
    L"Bağlı: %s",
    L"Bağlı: %s, salt okunur",
    L"Hizmet bölümleri: %d",
    L"Sistem diski gizlendi, bağlanamaz",
    L"Bir disk takın, burada görünecektir",
    L"Önceden bağlananlar",

    // connect options
    L"Salt okunur",
    L"Gezgin'de aç",
    L"Diğer seçenekler",
    L"Birim türü:",
    L"Otomatik",
    L"Bağlama noktası:",
    L"otomatik",
    L"Dağıtım:",

    // connection wizard
    L"Bağlantı sihirbazı",
    L"Adım %d / 3",
    L"Hangi diski açmak istiyorsunuz?",
    L"Diskiniz listede yok mu? Takın, burada kendiliğinden görünecektir.",
    L"Dosyalarınız hangi bölümde?",
    L"Emin değilseniz seçili olanı değiştirmeyin.",
    L"Dosyalarla ne yapmak istiyorsunuz?",
    L"Görüntülemek ve kopyalamak",
    L"Güvenli: diskte hiçbir şey değişmez",
    L"Görüntülemek, kopyalamak ve değiştirmek",
    L"Bu diske dosya kaydetmeniz veya dosya silmeniz gerekiyorsa",
    L"Bu birkaç dakika sürebilir. Bölüm şifreliyse parolası sorulur.",
    L"Tamam, dosyalarınız hazır",
    L"Dosyaları görmek için \"%s\" düğmesine basın.",
    L"İşiniz bitince buraya dönüp \"%s\" düğmesine basın. Diski ancak bundan sonra çıkarın.",
    L"İleri",
    L"Geri",

    // settings window
    L"wslpm ayarları",
    L"Dil",
    L"Tema",
    L"Sistem",
    L"Koyu",
    L"Açık",
    L"Hakkında",
    L"Kapat",

    // status line
    L"Hazır",
    L"Diskler yenileniyor...",
    L"Bağlanıyor...",
    L"Bağlantı kesiliyor...",
    L"'%s' (%s) sıkıştırılıyor...",
    L"İptal edildi",
    L"Önceki oturumdan geri yüklenen bağlamalar: %d",
    L"Disk listesi okunamadı. Yeniden denemek için \"Yenile\" düğmesine basın",

    // message box titles
    L"Hata",
    L"Onay",
    L"WSL2 bulunamadı",
    L"LUKS parolası",
    L"İşlem sürüyor",

    // prompts and messages
    L"Linux dağıtımı olan WSL2 bulunamadı.\n\n"
        L"Şu komutla kurun:  wsl --install\n"
        L"ve bu uygulamayı yeniden başlatın.",
    L"Bu bir sistem veya önyükleme diski. WSL'ye bağlamak onu Windows'tan alır\n"
        L"ve sistemi çökertebilir. Bağlama engellendi.",
    L"Geçerli bir bağlama noktası girin: /mnt/data gibi mutlak bir yol; boşluk, tırnak, \"..\" veya ters eğik çizgi içermemeli.",
    L"%s bağlama noktası zaten kullanımda",
    L"LUKS kapsayıcısının kilidini açmak için parolayı girin:",
    L"Yanlış parola veya anahtar. Yeniden deneyin:",
    L"Parolayı göster",
    L"Anahtar dosyası...",
    L"Anahtar dosyası okunamadı",
    L"Bu birim için %s gerekiyor, ancak %s içinde yok.\n\n"
        L"Şimdi kurulsun mu? İnternet gereklidir.",
    L"Windows bu diski kullanıyor: %s.\n\n"
        L"Diskin tamamı WSL'ye geçer ve birimin bağlantısı kesilene kadar bu sürücüler Windows'ta görünmez.\n\n"
        L"Devam edilsin mi?",
    L"Bazı birimler hâlâ bağlı.\n\n"
        L"Evet — bağlantılarını kes ve çık\n"
        L"Hayır — bağlı bırak ve çık",
    L"Bir işlem hâlâ sürüyor.\n\n"
        L"Biter bitmez pencere kapatılsın mı?",
    L"Yazma için bağlı birimler var. Önce bağlantılarını kesin, yoksa veri kaybolabilir.",
    L"Önce tüm birimlerin bağlantısını kesin: sıkıştırma WSL'yi tamamen kapatır.",
    L"Docker Desktop çalışıyor ve WSL içinde yer alıyor.\n\n"
        L"Sıkıştırma WSL'yi kapatır: tüm kapsayıcılar durur ve Docker imajını meşgul tutabilir. Önce Docker Desktop'tan çıkmak daha iyidir.\n\n"
        L"Kapsayıcılar durdurulup devam edilsin mi?",
    L"WSL imajı bulunamadı.",
    L"Bu imaj seyrek (sparse) bir dosya: WSL boş alanı Windows'a kendisi geri verir ve diskpart onu sıkıştıramaz.",
    L"Sıkıştırılacak WSL imajını seçin (tüm WSL dağıtımları kapatılacak):",
    L"Sıkıştır",
    L"Tamam",
    L"İptal",
    L"Disk takıldı, ancak WSL içinde hangi aygıt olduğu kesin olarak belirlenemedi. Aynı boyuttaki diğer diskleri çıkarıp yeniden deneyin.",
    L"Pencere sınıfı kaydedilemedi",
    L"Pencere oluşturulamadı",

    // operation results
    L"Erişim reddedildi. Yönetici ayrıcalıkları gerekli.",
    L"Disk Windows'a geri verilemedi:\n"
        L"%s",
    L"Disk güvenle çıkarıldı",
    L"Windows diski bırakmadı: bir program hâlâ onu kullanıyor. Programı kapatıp yeniden deneyin.",
    L"%s şurada kurulamadı: %s\n"
        L"%s",
    L"Birim bağlandı: %s",
    L"Eski ntfs sürücüsüyle salt okunur bağlandı (çekirdekte ntfs3 yok)",
    L"Bağlama hatası: %s",
    L"WSL içindeki %s klasörü boş değil ve birim içindeki dosyaları gizlerdi. \"Diğer seçenekler\" altında başka bir bağlama noktası seçin.",
    L"çıkış kodu %d",
    L"WSL zamanında yanıt vermedi",
    L"cryptsetup hatası: %s",
    L"LVM birim grubu bulunamadı",
    L"Mantıksal birim bulunamadı",
    L"Bağlanan mantıksal birimler: %d / %d",
    L"%s birimi kullanımda. Buradan açılan dosya ve pencereleri kapatıp yeniden deneyin.\n\n"
        L"Disk hâlâ bağlı, çıkarmayın.",
    L"Birim ayrıldı, ancak kapsayıcısı hâlâ açık:\n"
        L"%s",
    L"Birimin bağlantısı kesildi",
    L"VHDX dosyası bulunamadı: %s",
    L"wsl --shutdown başarısız oldu",
    L"Geçici betik dosyası oluşturulamadı",
    L"diskpart imajı sıkıştıramadı:\n"
        L"%s",
    L"VHDX sıkıştırıldı: %s → %s (%s kazanıldı)",
};
