#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Position {
public:
    int x, y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

class Box {
public:
    Position pos;
    bool inCorner;

    Box(int x, int y) : pos(x, y), inCorner(false) {}

    bool tryMove(int dx, int dy, Position blockedBy) {
        int nx = pos.x + dx;
        int ny = pos.y + dy;
        if (nx < 0 || nx >= 10 || ny < 0 || ny >= 10) return false;
        if (nx == blockedBy.x && ny == blockedBy.y) return false;
        pos.x = nx;
        pos.y = ny;
        return true;
    }
};

class Player {
public:
    Position pos;

    Player() : pos(0, 0) {}

    void move(int dx, int dy) {
        pos.x += dx;
        pos.y += dy;
    }

    bool getInput(int& dx, int& dy) {
        char ch;
        cout << "Hereket (w/a/s/d): ";
        cin >> ch;
        dx = 0; dy = 0;
        if (ch == 'w') dx = -1;
        else if (ch == 's') dx = 1;
        else if (ch == 'a') dy = -1;
        else if (ch == 'd') dy = 1;
        else return false;
        return true;
    }
};

class Game {
private:
    const int SIZE = 10;
    Player player;
    Box box1;
    Box box2;

    bool isCorner(int x, int y) {
        return (x == 0 && y == 0) || (x == 0 && y == SIZE-1) ||
               (x == SIZE-1 && y == 0) || (x == SIZE-1 && y == SIZE-1);
    }

    void draw() {
        cout << "\n";
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                Position cur(i, j);
                if (cur == player.pos)
                    cout << "@ ";
                else if (cur == box1.pos)
                    cout << "X ";
                else if (cur == box2.pos)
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

    bool checkWin() {
        return isCorner(box1.pos.x, box1.pos.y) &&
               isCorner(box2.pos.x, box2.pos.y);
    }

    void handleMove(int dx, int dy) {
        int nx = player.pos.x + dx;
        int ny = player.pos.y + dy;

        if (nx < 0 || nx >= SIZE || ny < 0 || ny >= SIZE) {
            cout << "Otaqdan cixirsan!\n";
            return;
        }

        Position next(nx, ny);

        if (next == box1.pos) {
            if (box1.tryMove(dx, dy, box2.pos))
                player.move(dx, dy);
        } else if (next == box2.pos) {
            if (box2.tryMove(dx, dy, box1.pos))
                player.move(dx, dy);
        } else {
            player.move(dx, dy);
        }
    }

public:
    Game() : box1(3, 3), box2(6, 6) {}

    void start() {
        cout << "=== QUTU OYUNU ===\n";
        cout << "@ - sen  X - qutu  * - kunc\n";
        cout << "Hər iki qutuyu kuncə apar!\n";
        draw();

        while (true) {
            int dx, dy;
            if (!player.getInput(dx, dy)) {
                cout << "Yalniz w/a/s/d!\n";
                continue;
            }

            handleMove(dx, dy);
            draw();

            if (checkWin()) {
                cout << "QAZANDIN! Her iki qutu kuncde!\n";
                break;
            }
        }

        cout << "\nCikmaq ucun Enter...\n";
        cin.ignore();
        cin.get();
    }
};

int main() {
    Game game;
    game.start();
    return 0;
}
