//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_INVADERS 10

char field[HEIGHT][WIDTH];
int playerPos = WIDTH / 2;

struct Invader {
    int x, y;
};

struct Invader invaders[MAX_INVADERS];
int invaderCount = 0;

void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1) {
                field[i][j] = ' ';
            } else {
                field[i][j] = ' ';
            }
        }
    }
    
    for (int i = 0; i < 5; i++) {
        invaders[invaderCount].x = i * 5 + 2;
        invaders[invaderCount].y = 1;
        invaderCount++;
    }
}

void drawGame() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos) {
                printf("^ ");
            } else {
                int found = 0;
                for (int k = 0; k < invaderCount; k++) {
                    if (invaders[k].x == j && invaders[k].y == i) {
                        printf("X ");
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("  ");
                }
            }
        }
        printf("\n");
    }
}

void moveInvaders() {
    for (int i = 0; i < invaderCount; i++) {
        invaders[i].y += 1;
        if (invaders[i].y >= HEIGHT) {
            // Resetting invaders if they pass the screen
            invaders[i] = invaders[--invaderCount];
            i--;
        }
    }
}

void shoot() {
    for (int i = HEIGHT - 2; i >= 0; i--) {
        for (int j = 0; j < invaderCount; j++) {
            if (invaders[j].x == playerPos && invaders[j].y == i) {
                // If shot hits an invader
                invaders[j] = invaders[--invaderCount];
                return;
            }
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void handleInput() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && playerPos > 0) {
            playerPos--;
        } else if (c == 'd' && playerPos < WIDTH - 1) {
            playerPos++;
        } else if (c == ' ') {
            shoot();
        }
    }
}

int main() {
    initGame();
    
    while (1) {
        handleInput();
        moveInvaders();
        drawGame();
        usleep(200000); // Slow down the game loop
    }
    
    return 0;
}