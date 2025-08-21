//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15
#define ALIEN_ROWS 3
#define ALIEN_COLS 5

char screen[HEIGHT][WIDTH + 1];
int playerPos = WIDTH / 2;
int aliens[ALIEN_ROWS][ALIEN_COLS] = {1, 1, 1, 1, 1,
                                       1, 1, 1, 1, 1,
                                       1, 1, 0, 1, 1};
int alienDirection = 1; // 1 = right, -1 = left

void initializeScreen() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null-terminate each line
    }
}

void drawScreen() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; ++i) {
        printf("%s\n", screen[i]);
    }
}

void updateScreen() {
    // Clear the screen
    initializeScreen();

    // Draw player
    screen[HEIGHT - 1][playerPos] = '^';

    // Draw aliens
    for (int i = 0; i < ALIEN_ROWS; ++i) {
        for (int j = 0; j < ALIEN_COLS; ++j) {
            if (aliens[i][j]) {
                screen[i][j + 2] = 'A'; // Offset a bit for better layout
            }
        }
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

void moveAliens() {
    int edge = 0;
    for (int i = 0; i < ALIEN_ROWS; ++i) {
        for (int j = 0; j < ALIEN_COLS; ++j) {
            if (aliens[i][j]) {
                if (j == 0 || j == ALIEN_COLS - 1) {
                    edge = 1;
                }
            }
        }
    }

    for (int i = 0; i < ALIEN_ROWS; ++i) {
        for (int j = 0; j < ALIEN_COLS; ++j) {
            if (aliens[i][j]) {
                aliens[i][j] = 0; // Remove the alien
            }
        }
    }

    if (edge) {
        alienDirection = -alienDirection; // Change direction
        for (int i = 0; i < ALIEN_ROWS; ++i) {
            for (int j = 0; j < ALIEN_COLS; ++j) {
                if (aliens[i][j]) {
                    aliens[i][j] = 1; // Re-add the alien
                }
            }
        }
    }
}

int main() {
    initializeScreen();
    while (1) {
        updateScreen();
        drawScreen();
        
        // Move aliens by direction
        moveAliens();

        // User input handling
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && playerPos > 0) {
                playerPos--; // Move left
            } else if (ch == 'd' && playerPos < WIDTH - 1) {
                playerPos++; // Move right
            } else if (ch == 'q') {
                break; // Quit game
            }
        }

        usleep(200000); // Control frame rate
    }
    
    return 0;
}