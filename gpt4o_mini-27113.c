//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 20
#define HEIGHT 15

char grid[HEIGHT][WIDTH];
int playerPos;
int invaders[5][WIDTH];
int invaderDirection = 1;

void initGame() {
    // Clear grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    // Initialize player position
    playerPos = WIDTH / 2;

    // Set up invaders
    for (int i = 0; i < 5; i++) {
        invaders[i][0] = 1;
        for (int j = 1; j < WIDTH; j++) {
            invaders[i][j] = ' ';
        }
        invaders[i][i + 1] = 'I'; // Place 'I' in grid for invaders
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == playerPos) {
                printf("A"); // Draw player
            } else {
                printf("%c", invaders[y][x]);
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void updateInvaders() {
    for (int i = 0; i < 5; i++) {
        if (invaders[i][0] == 1) {
            for (int j = 0; j < WIDTH - 1; j++) {
                if (invaders[i][j] == 'I') {
                    invaders[i][j] = ' ';
                    if (j + invaderDirection >= 0 && j + invaderDirection < WIDTH) {
                        invaders[i][j + invaderDirection] = 'I';
                    }
                    if (invaderDirection == 1 && j + invaderDirection >= WIDTH - 1) {
                        invaderDirection = -1;
                    }
                }
            }
        }
    }
}

int main() {
    initGame();

    while (1) {
        draw();
        updateInvaders();

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && playerPos > 0) {
                playerPos--;
            } else if (ch == 'd' && playerPos < WIDTH - 1) {
                playerPos++;
            } else if (ch == 'q') {
                break;  // Quit the game
            }
        }

        usleep(100000); // Delay for a while
    }

    return 0;
}