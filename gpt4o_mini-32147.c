//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.........#.......#",
    "#.#####.#.###.###.#",
    "#.......#.....#...#",
    "#####.#.#####.###.#",
    "#.....#.......#...#",
    "#.#.###.###.#.###.#",
    "#...#.........#...#",
    "###################",
};

int playerX = 1, playerY = 1;
int ghostX = 3, ghostY = 3;
int score = 0;

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX)
                printf("P"); // Player
            else if (i == ghostY && j == ghostX)
                printf("G"); // Ghost
            else
                printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    printf("\nScore: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int oldflags;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void moveGhost() {
    if (playerX > ghostX) ghostX++;
    else if (playerX < ghostX) ghostX--;

    if (playerY > ghostY) ghostY++;
    else if (playerY < ghostY) ghostY--;
}

void updatePlayer(int direction) {
    int newX = playerX, newY = playerY;
    if (direction == 'w') newY--;
    if (direction == 's') newY++;
    if (direction == 'a') newX--;
    if (direction == 'd') newX++;

    if (maze[newY][newX] != '#') {
        playerX = newX;
        playerY = newY;
    }

    if (maze[playerY][playerX] == '.') {
        score++;
        maze[playerY][playerX] = ' ';
    }
}

int main() {
    while (1) {
        draw();
        int key = kbhit();
        if (key) {
            if (key == 'q') break; // Quit the game
            updatePlayer(key);
        }
        moveGhost();
        usleep(200000); // Control the game speed
    }
    return 0;
}