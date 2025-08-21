//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#.................#",
    "#.#####.#####.####.#",
    "#.......#.........#",
    "#####.###.#######.#",
    "#.........#.......#",
    "#####.#####.#####.#",
    "#.................#",
    "###################",
};

int playerX = 1, playerY = 1;
int score = 0;
int gameOver = 0;

void drawMaze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
    printf("Use WASD to move! Press Q to quit.\n");
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;
    if(maze[newY][newX] != '#') {
        playerX = newX;
        playerY = newY;
        if (maze[newY][newX] == '.') {
            score++;
            maze[newY][newX] = ' ';
        }
    }
}

void gameLoop() {
    while (!gameOver) {
        drawMaze();
        if (kbhit()) {
            char input = getchar();
            switch (input) {
                case 'w':
                    movePlayer(0, -1);
                    break;
                case 's':
                    movePlayer(0, 1);
                    break;
                case 'a':
                    movePlayer(-1, 0);
                    break;
                case 'd':
                    movePlayer(1, 0);
                    break;
                case 'q':
                    gameOver = 1;
                    break;
                default:
                    break;
            }
        }
        usleep(100000);
    }
}

int main() {
    gameLoop();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}