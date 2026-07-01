#include <iostream>
#include "Maze.h"

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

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