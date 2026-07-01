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


Application Name
VS Code
Data Structures Used
1. 2D Array / Graph — The Core Maze Storage
At its core, a maze is a grid of cells. The most intuitive and efficient way to represent this structure is through a 2D Array.
How it works: Each coordinate $(x, y)$ in the grid stores an integer representing its specific state:
1 (Wall): Impassable by both the player and pathfinding algorithms.

0 (Path): Open space where the player and algorithms can move freely.

2 (Start) & 3 (End): The designated spawn point and destination.
Graph Connection: This 2D array functions essentially as a specialized Adjacency Matrix. Every open cell (0) acts as a Vertex (node), while adjacent open cells (Up, Down, Left, Right) form the Edges connecting them.
2. Stack — The "Trial and Error" Tool (Backtracking)
A Stack operates on the LIFO (Last In, First Out) principle, where the most recently added element is the first to be removed.
Role 1: Randomized Maze Generation (DFS): The algorithm selects a cell and carves out a path as deeply as possible. When it hits a "dead end" (surrounded by already visited cells), the algorithm pops the top cell off the Stack—backtracking to the previous cell to explore a new direction.

Role 2: Solving the Maze via DFS: The Stack keeps track of the current active path. If the algorithm wanders into a dead end, it pops the invalid cells one by one until it returns to an intersection (fork), then continues its search.
3. Queue — The "Flood-Fill" Tool for Shortest Path
A Queue operates on the FIFO (First In, First Out) principle, meaning the first element added is the first one processed.
Role: Solving the Maze via BFS:
Starting from the point of origin, the algorithm pushes all reachable neighboring cells into the Queue.

It then dequeues each cell one by one to inspect it, while simultaneously pushing that cell's neighbors to the back of the Queue.

This mechanism causes the search to ripple outward evenly in all directions, layer by layer (much like a ripple in water or a flood fill). Because it expands uniformly by distance, the first path to hit the End cell is guaranteed to be the shortest possible path.

4. Priority Queue — The "Smart Search" Tool (A*)
Unlike a standard Queue, a Priority Queue retrieves elements based on their priority level (highest or lowest priority first), regardless of when they were inserted.
Role: Solving the Maze via the A Algorithm:*
Standard BFS has a major drawback: it is "blind," expanding uniformly in all directions—even backwards, away from the goal.
The A* algorithm fixes this by assigning an evaluation score to each cell, known as the Priority Function: $f(x) = g(x) + h(x)$, where $g(x)$ is the actual cost (steps taken) from the start, and $h(x)$ is the heuristic cost (estimated straight-line distance) to the destination.
At each step, the Priority Queue always extracts the cell with the lowest $f(x)$ score to process first. As a result, A* zeroes in on the target intelligently, saving massive amounts of time by avoiding useless paths.
