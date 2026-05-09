#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int SIZE = 10;

int playerX = 0, playerY = 0;
int box1X, box1Y;
int box2X, box2Y;

bool isCorner(int x, int y) {
    return (x == 0 && y == 0) || (x == 0 && y == SIZE - 1) ||
        (x == SIZE - 1 && y == 0) || (x == SIZE - 1 && y == SIZE - 1);
}

void drawBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == playerX && j == playerY)
                cout << "@ ";
            else if ((i == box1X && j == box1Y) || (i == box2X && j == box2Y))
                cout << "X ";
            else if (isCorner(i, j))
                cout << "* ";
            else
                cout << ". ";
        }
        cout << "\n";
    }
    cout << "\n";
}

int main() {
    srand(time(0));

    box1X = 3; box1Y = 3;
    box2X = 6; box2Y = 6;

    cout << "=== QUTU OYUNU ===" << "\n";
    cout << "@ - sen, X - qutu, * - kunc" << "\n";
    cout << "Hereketler: w(yuxari) s(asagi) a(sol) d(sag)" << "\n";
    cout << "Hər iki qutuyu kuncə aparsan qazan!" << "\n\n";

    drawBoard();

    char move;

    while (true) {
        cout << "Hereket (w/a/s/d): ";
        cin >> move;

        int newX = playerX;
        int newY = playerY;

        if (move == 'w') 
            newX--;
        else if (move == 's')
            newX++;
        else if (move == 'a') 
            newY--;
        else if (move == 'd') 
            newY++;
        else {
            cout << "Yalniz w/a/s/d bas!" << "\n";
            continue;
        }

        if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
            cout << "Otaqdan cixirsan!" << "\n";
            continue;
        }

        bool moved = false;

        if (newX == box1X && newY == box1Y) {
            int bx = box1X + (newX - playerX);
            int by = box1Y + (newY - playerY);
            if (bx >= 0 && bx < SIZE && by >= 0 && by < SIZE && !(bx == box2X && by == box2Y)) {
                box1X = bx; box1Y = by;
                playerX = newX; playerY = newY;
                moved = true;
            }
        }
        else if (newX == box2X && newY == box2Y) {
            int bx = box2X + (newX - playerX);
            int by = box2Y + (newY - playerY);
            if (bx >= 0 && bx < SIZE && by >= 0 && by < SIZE && !(bx == box1X && by == box1Y)) {
                box2X = bx; box2Y = by;
                playerX = newX; playerY = newY;
                moved = true;
            }
        }
        else {
            playerX = newX; playerY = newY;
            moved = true;
        }

        cout << "\n";
        drawBoard();

        if (isCorner(box1X, box1Y) && isCorner(box2X, box2Y)) {
            cout << "QAZANDIN! Her iki qutu kuncde!" << "\n";
            break;
        }
    }

    cout << "\nCikmaq ucun Enter bas...";
    cin.ignore();
    cin.get();

    return 0;
}