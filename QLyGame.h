// GameController.h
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