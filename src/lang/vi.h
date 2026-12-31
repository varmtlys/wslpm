// Tiếng Việt. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kVi[] = {
    // window
    L"Ổ đĩa",
    L"Làm mới",
    L"Nén ảnh đĩa WSL",
    L"Cài đặt",
    L"Nhật ký",
    L"Sao chép",

    // disk and volume rows
    L"Kết nối",
    L"Ngắt kết nối",
    L"Mở",
    L"Tháo",
    L"Phân vùng %d, %s",
    L"Toàn bộ ổ đĩa, %s",
    L"Đã mã hóa, mật khẩu sẽ được hỏi khi kết nối",
    L"Ổ %s: trong Windows",
    L"Đã kết nối tại %s",
    L"Đã kết nối tại %s, chỉ đọc",
    L"Phân vùng dịch vụ: %d",
    L"Ổ đĩa hệ thống bị ẩn, không thể kết nối",
    L"Cắm ổ đĩa vào và nó sẽ hiện ở đây",
    L"Đã kết nối trước đó",

    // connect options
    L"Chỉ đọc",
    L"Mở trong Explorer",
    L"Tùy chọn khác",
    L"Loại ổ:",
    L"Tự động",
    L"Điểm gắn:",
    L"tự động",
    L"Bản phân phối:",

    // connection wizard
    L"Trợ giúp kết nối",
    L"Bước %d / 3",
    L"Bạn muốn mở ổ đĩa nào?",
    L"Ổ đĩa của bạn không có trong danh sách? Hãy cắm vào, nó sẽ tự hiện ở đây.",
    L"Tệp của bạn nằm ở phân vùng nào?",
    L"Nếu không chắc, hãy giữ nguyên mục đã chọn.",
    L"Bạn muốn làm gì với các tệp?",
    L"Xem và sao chép",
    L"An toàn: không có gì thay đổi trên ổ đĩa",
    L"Xem, sao chép và thay đổi",
    L"Khi bạn cần lưu tệp vào ổ đĩa này hoặc xóa bớt",
    L"Việc này có thể mất vài phút. Nếu phân vùng đã mã hóa, bạn sẽ được hỏi mật khẩu.",
    L"Xong, các tệp đã sẵn sàng",
    L"Nhấn \"%s\" để xem các tệp.",
    L"Khi dùng xong, hãy quay lại đây và nhấn \"%s\". Chỉ rút ổ đĩa sau khi làm việc đó.",
    L"Tiếp",
    L"Quay lại",

    // settings window
    L"Cài đặt wslpm",
    L"Ngôn ngữ",
    L"Giao diện",
    L"Hệ thống",
    L"Tối",
    L"Sáng",
    L"Giới thiệu",
    L"Đóng",

    // status line
    L"Sẵn sàng",
    L"Đang làm mới ổ đĩa...",
    L"Đang kết nối...",
    L"Đang ngắt kết nối...",
    L"Đang nén '%s' (%s)...",
    L"Đã hủy",
    L"Số điểm gắn khôi phục từ phiên trước: %d",
    L"Không thể đọc danh sách ổ đĩa. Nhấn \"Làm mới\" để thử lại",

    // message box titles
    L"Lỗi",
    L"Xác nhận",
    L"Không tìm thấy WSL2",
    L"Mật khẩu LUKS",
    L"Đang thực hiện",

    // prompts and messages
    L"Không tìm thấy WSL2 có bản phân phối Linux.\n\n"
        L"Cài đặt bằng lệnh:  wsl --install\n"
        L"rồi khởi động lại ứng dụng này.",
    L"Đây là ổ đĩa hệ thống hoặc khởi động. Gắn nó vào WSL sẽ lấy nó khỏi Windows\n"
        L"và có thể làm treo hệ thống. Thao tác gắn bị chặn.",
    L"Nhập điểm gắn hợp lệ: đường dẫn tuyệt đối như /mnt/data, không có dấu cách, dấu nháy, \"..\" hoặc dấu gạch chéo ngược.",
    L"Điểm gắn %s đã được sử dụng",
    L"Nhập mật khẩu để mở khóa vùng chứa LUKS:",
    L"Sai mật khẩu hoặc khóa. Hãy thử lại:",
    L"Hiện mật khẩu",
    L"Tệp khóa...",
    L"Không thể đọc tệp khóa",
    L"Ổ này cần %s, nhưng %s không có.\n\n"
        L"Cài đặt ngay? Cần có internet.",
    L"Windows đang dùng ổ đĩa này: %s.\n\n"
        L"Toàn bộ ổ đĩa sẽ chuyển sang WSL và các ổ này sẽ biến mất khỏi Windows cho đến khi ngắt kết nối.\n\n"
        L"Tiếp tục?",
    L"Một số ổ vẫn đang kết nối.\n\n"
        L"Có — ngắt kết nối rồi thoát\n"
        L"Không — giữ kết nối rồi thoát",
    L"Một thao tác vẫn đang chạy.\n\n"
        L"Đóng cửa sổ ngay khi nó hoàn tất?",
    L"Có ổ đang được kết nối để ghi. Hãy ngắt kết nối trước, nếu không có thể mất dữ liệu.",
    L"Hãy ngắt kết nối tất cả các ổ trước: việc nén sẽ tắt hoàn toàn WSL.",
    L"Docker Desktop đang chạy và nằm trong WSL.\n\n"
        L"Việc nén sẽ tắt WSL: mọi container sẽ dừng và Docker có thể vẫn giữ ảnh đĩa của nó. Tốt hơn là thoát Docker Desktop trước.\n\n"
        L"Dừng các container và tiếp tục?",
    L"Không tìm thấy ảnh đĩa WSL nào.",
    L"Ảnh đĩa này là tệp thưa (sparse): WSL tự trả dung lượng trống cho Windows và diskpart không thể nén nó.",
    L"Chọn ảnh đĩa WSL để nén (tất cả bản phân phối WSL sẽ bị tắt):",
    L"Nén",
    L"OK",
    L"Hủy",
    L"Ổ đĩa đã được gắn, nhưng không thể xác định chắc chắn nó là thiết bị nào trong WSL. Hãy rút các ổ đĩa khác có cùng dung lượng rồi thử lại.",
    L"Không thể đăng ký lớp cửa sổ",
    L"Không thể tạo cửa sổ",

    // operation results
    L"Truy cập bị từ chối. Cần quyền quản trị viên.",
    L"Không thể trả ổ đĩa lại cho Windows:\n"
        L"%s",
    L"Đã tháo ổ đĩa an toàn",
    L"Windows chưa nhả ổ đĩa: vẫn có chương trình đang dùng nó. Hãy đóng chương trình đó rồi thử lại.",
    L"Không thể cài đặt %s trong %s:\n"
        L"%s",
    L"Ổ đã kết nối tại %s",
    L"Đã gắn chỉ đọc bằng trình điều khiển ntfs cũ (nhân không có ntfs3)",
    L"Lỗi gắn: %s",
    L"Thư mục %s trong WSL không trống và ổ sẽ che mất các tệp trong đó. Hãy chọn điểm gắn khác trong \"Tùy chọn khác\".",
    L"mã thoát %d",
    L"WSL không trả lời kịp thời",
    L"Lỗi cryptsetup: %s",
    L"Không tìm thấy nhóm ổ LVM",
    L"Không tìm thấy ổ logic nào",
    L"Đã gắn %d trên %d ổ logic",
    L"Ổ %s đang được sử dụng. Hãy đóng các tệp và cửa sổ mở từ đó rồi thử lại.\n\n"
        L"Ổ đĩa vẫn đang kết nối, đừng rút ra.",
    L"Ổ đã được tháo gắn, nhưng vùng chứa của nó vẫn mở:\n"
        L"%s",
    L"Đã ngắt kết nối ổ",
    L"Không tìm thấy tệp VHDX: %s",
    L"wsl --shutdown thất bại",
    L"Không thể tạo tệp tập lệnh tạm thời",
    L"diskpart không thể nén ảnh đĩa:\n"
        L"%s",
    L"Đã nén VHDX: %s → %s (tiết kiệm %s)",
};
