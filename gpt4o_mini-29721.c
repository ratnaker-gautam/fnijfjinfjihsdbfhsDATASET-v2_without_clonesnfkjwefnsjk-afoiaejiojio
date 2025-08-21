//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char grid[HEIGHT][WIDTH];
int pacX, pacY, ghosts[GHOST_COUNT][2];
int score = 0;

void setup() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) ? '#' : ' ';
        }
    }
    pacX = 1; pacY = 1;
    grid[pacY][pacX] = 'P';
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i][0] = rand() % (HEIGHT - 2) + 1;
        ghosts[i][1] = rand() % (WIDTH - 2) + 1;
        grid[ghosts[i][0]][ghosts[i][1]] = 'G';
    }
}

void draw() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int get_char() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int is_collision(int x, int y) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i][0] == y && ghosts[i][1] == x) {
            return 1;
        }
    }
    return 0;
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4;
        int newY = ghosts[i][0], newX = ghosts[i][1];
        switch (direction) {
            case 0: newY--; break; // Up
            case 1: newY++; break; // Down
            case 2: newX--; break; // Left
            case 3: newX++; break; // Right
        }
        if (grid[newY][newX] != '#' && grid[newY][newX] != 'P') {
            grid[ghosts[i][0]][ghosts[i][1]] = ' ';
            ghosts[i][0] = newY;
            ghosts[i][1] = newX;
            grid[newY][newX] = 'G';
        }
    }
}

void move_pacman(int dx, int dy) {
    int newX = pacX + dx, newY = pacY + dy;
    if (grid[newY][newX] != '#') {
        grid[pacY][pacX] = ' ';
        pacX = newX;
        pacY = newY;
        grid[pacY][pacX] = 'P';
        score++;
    }
}

int main() {
    srand(time(NULL));
    setup();
    while (1) {
        draw();
        if (is_collision(pacX, pacY)) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }
        int move = get_char();
        switch (move) {
            case 'w': move_pacman(0, -1); break; // Up
            case 's': move_pacman(0, 1); break;  // Down
            case 'a': move_pacman(-1, 0); break; // Left
            case 'd': move_pacman(1, 0); break;  // Right
        }
        move_ghosts();
    }
    return 0;
}