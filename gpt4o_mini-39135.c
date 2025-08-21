//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15
#define MAX_ALIENS 5

char grid[HEIGHT][WIDTH];
int playerPos;
int aliens[MAX_ALIENS][2]; // Each alien has an x,y position
int alienCount;

void initGame() {
    // Initialize the grid with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    playerPos = WIDTH / 2; // Start player in the middle
    alienCount = 0; // Initialize alien count

    // Create aliens
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i][0] = rand() % WIDTH;
        aliens[i][1] = i; // Stack them vertically
        alienCount++;
    }
}

void drawGrid() {
    // Clear the screen
    printf("\033[H\033[J");

    // Draw the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos) {
                printf("^"); // Draw the player
            } else {
                int isAlien = 0;
                for (int k = 0; k < alienCount; k++) {
                    if (aliens[k][0] == j && aliens[k][1] == i) {
                        printf("A"); // Draw aliens
                        isAlien = 1;
                        break;
                    }
                }
                if (!isAlien) {
                    printf("%c", grid[i][j]);
                }
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void movePlayer(int direction) {
    playerPos += direction;
    if (playerPos < 0) playerPos = 0;
    if (playerPos >= WIDTH) playerPos = WIDTH - 1;
}

void moveAliens() {
    for (int i = 0; i < alienCount; i++) {
        aliens[i][1]++;
        if (aliens[i][1] >= HEIGHT) {
            printf("Game Over! An alien has invaded!\n");
            exit(0);
        }
    }
}

void shoot() {
    int bulletPos = HEIGHT - 2;
    while (bulletPos >= 0) {
        for (int i = 0; i < alienCount; i++) {
            if (aliens[i][0] == playerPos && aliens[i][1] == bulletPos) {
                // Hit an alien!
                aliens[i][0] = -1; // Mark as hit
                aliens[i][1] = -1;
                printf("Hit an alien!\n");
                return;
            }
        }
        bulletPos--;
    }
}

int main() {
    srand(time(NULL));
    initGame();

    while (1) {
        drawGrid();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a') {
                movePlayer(-1); // Move left
            } else if (c == 'd') {
                movePlayer(1); // Move right
            } else if (c == ' ') {
                shoot(); // Shoot
            }
        }

        moveAliens();
        usleep(300000); // Control speed
    }
    return 0;
}