#include "Maze.h"

Maze::Maze(int w, int h) {
    resetMaze(w, h);
}

void Maze::resetMaze(int newW, int newH) {
    width = newW;
    height = newH;
    grid.assign(height, std::vector<Cell>(width));
    startCell = { 0, 0 };
    endCell = { width - 1, height - 1 };
    playerPos = startCell;
}

bool Maze::isValid(int x, int y) const {
    return (x >= 0 && x < width && y >= 0 && y < height);
}

// Tìm các ô hàng xóm ch?a ghé th?m (Ph?c v? cho t?o mê cung)
std::vector<Point> Maze::getUnvisitedNeighbors(int x, int y) {
    std::vector<Point> neighbors;
    int dx[] = { 0, 0, -1, 1 };
    int dy[] = { -1, 1, 0, 0 };

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (isValid(nx, ny) && !grid[ny][nx].visited) {
            neighbors.push_back({ nx, ny });
        }
    }
    return neighbors;
}

// Phá t??ng ng?n cách gi?a 2 ô c?nh nhau
void Maze::breakWall(Point current, Point next) {
    if (current.x == next.x) {
        if (current.y > next.y) { // ?i lên
            grid[current.y][current.x].topWall = false;
            grid[next.y][next.x].bottomWall = false;
        }
        else { // ?i xu?ng
            grid[current.y][current.x].bottomWall = false;
            grid[next.y][next.x].topWall = false;
        }
    }
    else {
        if (current.x > next.x) { // Sang trái
            grid[current.y][current.x].leftWall = false;
            grid[next.y][next.x].rightWall = false;
        }
        else { // Sang ph?i
            grid[current.y][current.x].rightWall = false;
            grid[next.y][next.x].leftWall = false;
        }
    }
}

// 1. Thu?t toán T?o mê cung ng?u nhiên (Recursive Backtracker b?ng STACK)
void Maze::generateMaze() {
    // Reset l?i tr?ng thái ban ??u
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            grid[y][x] = Cell();
        }
    }
    playerPos = startCell;

    std::stack<Point> s; // Áp d?ng C?u trúc d? li?u STACK
    Point current = startCell;
    grid[current.y][current.x].visited = true;
    s.push(current);

    while (!s.empty()) {
        current = s.top();
        std::vector<Point> neighbors = getUnvisitedNeighbors(current.x, current.y);

        if (!neighbors.empty()) {
            // Ch?n ng?u nhiên m?t hàng xóm
            Point next = neighbors[rand() % neighbors.size()];
            breakWall(current, next);
            grid[next.y][next.x].visited = true;
            s.push(next);
        }
        else {
            s.pop(); // ???ng c?t -> Backtrack (Quay lui)
        }
    }
}

// 2. Hi?n th? mê cung ASCII lên Terminal
void Maze::display() const {
    for (int y = 0; y < height; ++y) {
        // V? t??ng trên c?a hàng
        for (int x = 0; x < width; ++x) {
            std::cout << (grid[y][x].topWall ? "+---" : "+   ");
        }
        std::cout << "+\n";

        // V? t??ng d?c và n?i dung ô
        for (int x = 0; x < width; ++x) {
            std::cout << (grid[y][x].leftWall ? "|" : " ");

            // Hi?n th? v? trí ??c bi?t
            if (x == playerPos.x && y == playerPos.y) std::cout << " P "; // Player
            else if (x == endCell.x && y == endCell.y) std::cout << " E "; // End
            else std::cout << "   ";
        }
        std::cout << "|\n";
    }
    // V? t??ng ?áy cu?i cùng
    for (int x = 0; x < width; ++x) std::cout << "+---";
    std::cout << "+\n";
}

// 3. Ng??i ch?i t? gi?i b?ng W/A/S/D
bool Maze::movePlayer(char direction) {
    int cx = playerPos.x;
    int cy = playerPos.y;

    if ((direction == 'w' || direction == 'W') && !grid[cy][cx].topWall) playerPos.y--;
    else if ((direction == 's' || direction == 'S') && !grid[cy][cx].bottomWall) playerPos.y++;
    else if ((direction == 'a' || direction == 'A') && !grid[cy][cx].leftWall) playerPos.x--;
    else if ((direction == 'd' || direction == 'D') && !grid[cy][cx].rightWall) playerPos.x++;
    else return false; // Di chuy?n không h?p l? (b? v??ng t??ng)

    return true;
}

// 4. Gi?i b?ng BFS (Tìm ???ng ng?n nh?t - Dùng QUEUE)
std::vector<Point> Maze::solveBFS() {
    std::queue<Point> q; // Áp d?ng C?u trúc d? li?u QUEUE
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::vector<std::vector<Point>> parent(height, std::vector<Point>(width, { -1, -1 }));

    q.push(startCell);
    visited[startCell.y][startCell.x] = true;

    bool found = false;
    while (!q.empty()) {
        Point curr = q.front();
        q.pop();

        if (curr == endCell) { found = true; break; }

        int cx = curr.x, cy = curr.y;
        // Ki?m tra 4 h??ng ?i có b? ch?n b?i t??ng không
        if (!grid[cy][cx].topWall && !visited[cy - 1][cx]) { parent[cy - 1][cx] = curr; visited[cy - 1][cx] = true; q.push({ cx, cy - 1 }); }
        if (!grid[cy][cx].bottomWall && !visited[cy + 1][cx]) { parent[cy + 1][cx] = curr; visited[cy + 1][cx] = true; q.push({ cx, cy + 1 }); }
        if (!grid[cy][cx].leftWall && !visited[cy][cx - 1]) { parent[cy][cx - 1] = curr; visited[cy][cx - 1] = true; q.push({ cx - 1, cy }); }
        if (!grid[cy][cx].rightWall && !visited[cy][cx + 1]) { parent[cy][cx + 1] = curr; visited[cy][cx + 1] = true; q.push({ cx + 1, cy }); }
    }

    std::vector<Point> path;
    if (found) {
        Point curr = endCell;
        while (!(curr == Point{ -1, -1 })) {
            path.push_back(curr);
            curr = parent[curr.y][curr.x];
        }
        std::reverse(path.begin(), path.end());
    }
    return path;
}

// 5. Gi?i b?ng DFS (Dùng STACK)
std::vector<Point> Maze::solveDFS() {
    std::stack<Point> s; // Áp d?ng C?u trúc d? li?u STACK
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::vector<std::vector<Point>> parent(height, std::vector<Point>(width, { -1, -1 }));

    s.push(startCell);
    visited[startCell.y][startCell.x] = true;

    bool found = false;
    while (!s.empty()) {
        Point curr = s.top();
        s.pop();

        if (curr == endCell) { found = true; break; }

        int cx = curr.x, cy = curr.y;
        if (!grid[cy][cx].rightWall && !visited[cy][cx + 1]) { parent[cy][cx + 1] = curr; visited[cy][cx + 1] = true; s.push({ cx + 1, cy }); }
        if (!grid[cy][cx].bottomWall && !visited[cy + 1][cx]) { parent[cy + 1][cx] = curr; visited[cy + 1][cx] = true; s.push({ cx, cy + 1 }); }
        if (!grid[cy][cx].leftWall && !visited[cy][cx - 1]) { parent[cy][cx - 1] = curr; visited[cy][cx - 1] = true; s.push({ cx - 1, cy }); }
        if (!grid[cy][cx].topWall && !visited[cy - 1][cx]) { parent[cy - 1][cx] = curr; visited[cy - 1][cx] = true; s.push({ cx, cy - 1 }); }
    }

    std::vector<Point> path;
    if (found) {
        Point curr = endCell;
        while (!(curr == Point{ -1, -1 })) {
            path.push_back(curr);
            curr = parent[curr.y][curr.x];
        }
        std::reverse(path.begin(), path.end());
    }
    return path;
}

// 6. So sánh BFS và DFS
void Maze::compareAlgorithms() {
    auto bfsPath = solveBFS();
    auto dfsPath = solveDFS();
    std::cout << "\n=== KET QUA SO SANH ===\n";
    std::cout << "Do dai duong di cua BFS (Ngan nhat): " << bfsPath.size() << " o.\n";
    std::cout << "Do dai duong di cua DFS: " << dfsPath.size() << " o.\n";
    if (bfsPath.size() <= dfsPath.size()) {
        std::cout << "=> BFS tim ra duong ngan hon hoac bang DFS!\n";
    }
}