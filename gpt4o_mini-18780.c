//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NUM_ALIENS 5
#define ALIEN_CHAR 'A'
#define PLAYER_CHAR '^'
#define BULLET_CHAR '|'
#define EMPTY_CHAR ' '

char grid[HEIGHT][WIDTH];
int playerPos = WIDTH / 2;
int bulletPos = -1;
int score = 0;
int gameOver = 0;

void clearScreen() {
    printf("\e[1;1H\e[2J");
}

void initializeGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = EMPTY_CHAR;
        }
    }
}

void drawGrid() {
    clearScreen();
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

void placePlayer() {
    grid[HEIGHT - 1][playerPos] = PLAYER_CHAR;
}

void moveAlienDown(int row) {
    srand(time(NULL));
    int alienCol = rand() % (WIDTH - 2) + 1; // -1 and +1 to avoid bounds
    grid[row][alienCol] = ALIEN_CHAR;
}

void updateBullets() {
    if (bulletPos >= 0) {
        for (int i = HEIGHT - 1; i > 0; --i) {
            if (grid[i][bulletPos] == BULLET_CHAR) {
                grid[i][bulletPos] = EMPTY_CHAR;
                if (i > 0) {
                    grid[i - 1][bulletPos] = BULLET_CHAR;
                } else {
                    bulletPos = -1;
                }
                break;
            }
        }
    }
}

void checkCollisions() {
    if (bulletPos >= 0) {
        for (int i = 0; i < HEIGHT; ++i) {
            if (grid[i][bulletPos] == ALIEN_CHAR) {
                grid[i][bulletPos] = EMPTY_CHAR;
                bulletPos = -1;
                score += 10;
            }
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    return c != EOF ? c : -1;
}

void handleInput() {
    int input = kbhit();
    if (input != -1) {
        if (input == 'a' && playerPos > 0) {
            grid[HEIGHT - 1][playerPos] = EMPTY_CHAR;
            playerPos--;
        } else if (input == 'd' && playerPos < WIDTH - 1) {
            grid[HEIGHT - 1][playerPos] = EMPTY_CHAR;
            playerPos++;
        } else if (input == ' ') {
            if (bulletPos == -1) {
                bulletPos = playerPos;
                grid[HEIGHT - 2][bulletPos] = BULLET_CHAR;
            }
        } else if (input == 'q') {
            gameOver = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();
    placePlayer();

    int alienCount = 0;
    while (!gameOver) {
        if (alienCount < NUM_ALIENS) {
            moveAlienDown(alienCount);
            alienCount++;
        }
        
        handleInput();
        updateBullets();
        checkCollisions();
        drawGrid();

        usleep(150000); // Delay
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}