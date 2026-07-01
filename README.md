# AnhKiet
#//Maze.h
#include <vector>
#include <stack>
#include <queue>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

struct Cell {
    bool visited = false;
    bool topWall = true;
    bool bottomWall = true;
    bool leftWall = true;
    bool rightWall = true;
    char displayChar = ' ';
};

class Maze {
private:
    int width, height;
    std::vector<std::vector<Cell>> grid;
    Point startCell;
    Point endCell;
    Point playerPos;

    bool isValid(int x, int y) const;
    std::vector<Point> getUnvisitedNeighbors(int x, int y);
    void breakWall(Point current, Point next);

public:
    Maze(int w, int h);
    void generateMaze();
    void display() const;
    bool movePlayer(char direction);
    std::vector<Point> solveBFS();
    std::vector<Point> solveDFS();
    void compareAlgorithms();
    void resetMaze(int newW, int newH);
    bool isGameWon() const { return playerPos == endCell; }
};


// Point.h
struct Point {
    int x, y;

    // Thu?n ti?n cho vi?c so sánh t?a ?? trong Queue/Stack
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

struct Cell {
    bool visited = false;
    bool topWall = true;
    bool bottomWall = true;
    bool leftWall = true;
    bool rightWall = true;
    // Có th? thêm tr?ng thái ?? ph?c v? vi?c hi?n th? (Ng??i ch?i, ???ng ?i c?a BFS/DFS)
    char displayChar = ' ';
};

// QLyGame.h
#pragma once
#include "Maze.h"

class GameController {
private:
    Maze* maze;
    int currentWidth;
    int currentHeight;

    void printMenu() const;
    void handlePlayMode();
    void handleChangeDifficulty();

public:
    GameController();
    ~GameController();
    void run(); // Hàm ch?y chính, ch?a vòng l?p Menu
};

#include <iostream>
#include "Maze.h"

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

//main.cpp
int main() {
    std::srand(std::time(nullptr));
    int w = 10, h = 5; // ?? khó m?c ??nh
    Maze maze(w, h);
    maze.generateMaze();

    int choice;
    do {
        std::cout << "\n====== MENU GAME ME CUNG ======\n";
        std::cout << "1. Tao me cung moi\n";
        std::cout << "2. Hien thi me cung hien tai\n";
        std::cout << "3. Tu choi (W/A/S/D)\n";
        std::cout << "4. Tu dong giai bang BFS (Duong ngan nhat)\n";
        std::cout << "5. Tu dong giai bang DFS\n";
        std::cout << "6. So sanh thuat toan BFS vs DFS\n";
        std::cout << "7. Thay doi do kho (Kich thuoc)\n";
        std::cout << "0. Thoat chuong trinh\n";
        std::cout << "Nhap lua chon cua ban: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            maze.generateMaze();
            std::cout << "Da tao me cung moi ngau nhien!\n";
            break;
        case 2:
            clearScreen();
            maze.display();
            break;
        case 3: {
            clearScreen();
            std::cout << "Dung W (len), S (xuong), A (trai), D (phai). Nhan 'q' de thoat che do choi.\n";
            char move;
            while (!maze.isGameWon()) {
                maze.display();
                std::cout << "Nhap huong di: ";
                std::cin >> move;
                if (move == 'q' || move == 'Q') break;
                clearScreen();
                if (!maze.movePlayer(move)) {
                    std::cout << "Oai! Vuong tuong roi, khong di duoc!\n";
                }
            }
            if (maze.isGameWon()) {
                clearScreen();
                maze.display();
                std::cout << "CHUC MUNG BAN DA CHIEN THANG ME CUNG!!\n";
            }
            break;
        }
        case 4: {
            auto path = maze.solveBFS();
            std::cout << "Duong di tim boi BFS:\n";
            for (auto p : path) std::cout << "(" << p.x << "," << p.y << ") -> ";
            std::cout << "Dich!\n";
            break;
        }
        case 5: {
            auto path = maze.solveDFS();
            std::cout << "Duong di tim boi DFS:\n";
            for (auto p : path) std::cout << "(" << p.x << "," << p.y << ") -> ";
            std::cout << "Dich!\n";
            break;
        }
        case 6:
            maze.compareAlgorithms();
            break;
        case 7:
            std::cout << "Nhap chieu rong moi: "; std::cin >> w;
            std::cout << "Nhap chieu cao moi: "; std::cin >> h;
            maze.resetMaze(w, h);
            maze.generateMaze();
            std::cout << "Da cap nhat kich thuoc me cung moi!\n";
            break;
        case 0:
            std::cout << "Tam biet!\n";
            break;
        default:
            std::cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);

    return 0;
}

//maze.cpp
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
