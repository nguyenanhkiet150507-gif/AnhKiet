## Tên ứng dụng
VS Code
# Cấu trúc dữ liệu sử dụng
#1.Mảng 2 chiều (2D Array) / Đồ thị (Graph) — Bộ não lưu trữ mê cung
Mê cung bản chất là một mạng lưới các ô vuông. Cách tự nhiên và hiệu quả nhất để biểu diễn nó là dùng mảng 2 chiều.
Cách hoạt động: Mỗi ô tọa độ (x, y) sẽ lưu một giá trị số nguyên để đại diện cho trạng thái của ô đó:

1 (Tường): Người chơi không thể đi xuyên qua.

0 (Đường đi): Người chơi và thuật toán có thể di chuyển.

2 (Start) & 3 (End): Điểm xuất phát và điểm đích.

2. Stack (Ngăn xếp) — Công cụ "Thử và Sai" (Backtracking)
Stack hoạt động theo cơ chế LIFO (Last In, First Out - Vào sau, ra trước)
Vai trò 1: Tạo mê cung ngẫu nhiên (DFS): Thuật toán chọn một ô, đi sâu nhất có thể để phá tường tạo đường. Khi đi vào "ngõ cụt" (xung quanh toàn là ô đã duyệt), thuật toán sẽ lấy phần tử trên cùng của Stack ra (pop) để quay lui (backtrack) lại ô trước đó và tìm hướng đi mới.

Vai trò 2: Giải mê cung bằng DFS: Stack lưu lại lộ trình hiện tại. Nếu thuật toán đi nhầm vào đường cụt, nó chỉ cần pop dần các ô cụt ra cho đến khi trở lại một ngã ba, ngã tư rồi tiếp tục đi tiếp.

3. Queue (Hàng đợi) — Công cụ "Loang" tìm đường ngắn nhất
Queue hoạt động theo cơ chế FIFO (First In, First Out - Vào trước, ra trước)
Vai trò: Giải mê cung bằng BFS: * Từ điểm xuất phát, thuật toán sẽ bỏ tất cả các ô hàng xóm đi được vào Queue.

Sau đó, nó lần lượt lấy từng ô ra để kiểm tra và lại bỏ các hàng xóm của ô đó vào đuôi Queue.

Cơ chế này khiến thuật toán tìm kiếm lan rộng đều ra mọi hướng theo từng lớp (giống như vết dầu loang hoặc sóng nước). Vì nó loang đều theo khoảng cách tăng dần, nên ô đầu tiên chạm được vào điểm Đích chắc chắn thuộc đường đi ngắn nhất.

4. Priority Queue (Hàng đợi ưu tiên) — Công cụ "Tìm kiếm thông minh" (A*)
Phần tử nào có "độ ưu tiên" cao nhất (hoặc thấp nhất) sẽ được ra trước, bất kể nó vào lúc nào.
ai trò: Giải mê cung bằng thuật toán A* (A-Star):BFS có nhược điểm là "mù quáng", nó loang đều ra mọi hướng kể cả hướng đi ngược lại với đích.Thuật toán A* khắc phục điều này bằng cách gán cho mỗi ô một con số gọi là Độ ưu tiên $f(x) = g(x) + h(x)$, trong đó $g(x)$ là số bước đã đi từ điểm đầu, và $h(x)$ là khoảng cách ước lượng từ ô hiện tại tới Đích (đoạn đường chim bay).Mỗi bước, Priority Queue sẽ luôn lôi ô có tổng khoảng cách $f(x)$ nhỏ nhất ra để duyệt trước. Nhờ vậy, thuật toán A* sẽ luôn hướng thẳng về phía đích một cách thông minh, giúp tiết kiệm thời gian duyệt các ô vô ích.
