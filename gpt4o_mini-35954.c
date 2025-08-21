//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

char map[HEIGHT][WIDTH + 1] = {
    "###################",
    "#...............#.#",
    "#.###.###.###.#.#.#",
    "#...#...#.....#...#",
    "#.#.###.#.#####.#.#",
    "#.#.....#.......#.#",
    "#.###.###.###.###.#",
    "#...............#.#",
    "###################",
    "###################"
};

Position pacman;
int score = 0;
int gameOver = 0;

void printMap() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", map[i]);
    }
    printf("Score: %d\n", score);
}

void placePacman() {
    map[pacman.y][pacman.x] = 'P';
}

void removePacman() {
    map[pacman.y][pacman.x] = '.';
}

int keyPressing() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void movePacman(int dx, int dy) {
    int newX = pacman.x + dx;
    int newY = pacman.y + dy;

    if (map[newY][newX] != '#') {
        if (map[newY][newX] == '.') {
            score++;
        }
        removePacman();
        pacman.x = newX;
        pacman.y = newY;
        placePacman();
    }
}

void setupGame() {
    pacman.x = 1;
    pacman.y = 1;
    placePacman();
}

int main() {
    setupGame();

    while (!gameOver) {
        printMap();
        int key = keyPressing();

        switch (key) {
            case 'w':
                movePacman(0, -1);
                break;
            case 's':
                movePacman(0, 1);
                break;
            case 'a':
                movePacman(-1, 0);
                break;
            case 'd':
                movePacman(1, 0);
                break;
            case 'q':
                gameOver = 1;
                break;
            default:
                break;
        }
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}