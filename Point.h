// Cell.h
#pragma once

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