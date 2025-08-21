//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'
#define WALL '#'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1;
int ghost_x = WIDTH - 2, ghost_y = HEIGHT - 2;
int score = 0;
int gameOver = 0;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // Set walls
            } else {
                grid[i][j] = DOT; // Set dots
            }
        }
    }
    grid[pacman_y][pacman_x] = PACMAN;
    grid[ghost_y][ghost_x] = GHOST;
}

void display() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void moveGhost() {
    int prev_x = ghost_x, prev_y = ghost_y;
    if (pacman_x < ghost_x) ghost_x--;
    else if (pacman_x > ghost_x) ghost_x++;
    if (pacman_y < ghost_y) ghost_y--;
    else if (pacman_y > ghost_y) ghost_y++;

    // Check for collision and reset ghost position if colliding
    if (grid[ghost_y][ghost_x] == PACMAN) {
        gameOver = 1;
    }

    grid[prev_y][prev_x] = EMPTY; 
    grid[ghost_y][ghost_x] = GHOST; 
}

void update() {
    if (grid[pacman_y][pacman_x] == DOT) {
        score++;
    }
    grid[pacman_y][pacman_x] = PACMAN;
    moveGhost();
}

void movePacman(char direction) {
    int prev_x = pacman_x, prev_y = pacman_y;
    if (direction == 'w' && grid[pacman_y - 1][pacman_x] != WALL) pacman_y--;
    else if (direction == 's' && grid[pacman_y + 1][pacman_x] != WALL) pacman_y++;
    else if (direction == 'a' && grid[pacman_y][pacman_x - 1] != WALL) pacman_x--;
    else if (direction == 'd' && grid[pacman_y][pacman_x + 1] != WALL) pacman_x++;

    if (grid[pacman_y][pacman_x] != WALL) {
        grid[prev_y][prev_x] = EMPTY;
        update();
    }
}

int main() {
    char input;
    initGrid();
    while (!gameOver) {
        display();
        if (kbhit()) {
            input = getchar();
            movePacman(input);
        }
        usleep(100000); // Sleep for 0.1 seconds
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}