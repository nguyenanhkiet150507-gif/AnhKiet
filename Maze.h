#pragma once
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