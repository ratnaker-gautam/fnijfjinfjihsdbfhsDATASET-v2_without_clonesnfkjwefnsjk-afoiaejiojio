//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS 10

char screen[HEIGHT][WIDTH];
int playerPos;
int invaderPos[INVADERS];
int score = 0;
int gameOver = 0;

void setup() {
    // Initialize screen with blanks
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    
    // Set player position
    playerPos = WIDTH / 2;

    // Setup invader positions
    for (int i = 0; i < INVADERS; i++) {
        invaderPos[i] = (i % 5) * 6 + 2; // Spread out horizontally
    }
}

void draw() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos) {
                screen[i][j] = '^'; // Draw the player
            } 
            else {
                screen[i][j] = ' '; // Fill empty space
            }

            // Draw invaders
            for (int k = 0; k < INVADERS; k++) {
                if (i < 5 && j == invaderPos[k]) {
                    screen[i][j] = '*'; // Draw invaders
                }
            }
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    if (gameOver) {
        printf("Game Over! Final Score: %d\n", score);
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

void update() {
    for (int i = 0; i < INVADERS; i++) {
        if (invaderPos[i] == playerPos || invaderPos[i] < playerPos + 2) {
            gameOver = 1; // Check for collision
        }
    }
}

void shoot() {
    for (int i = 0; i < INVADERS; i++) {
        if (invaderPos[i] == playerPos) {
            invaderPos[i] = -1; // Remove invader
            score += 100;
            break;
        }
    }
}

int main() {
    setup();
    while (!gameOver) {
        draw();
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && playerPos > 0) {
                playerPos--; // Move left
            }
            else if (c == 'd' && playerPos < WIDTH - 1) {
                playerPos++; // Move right
            }
            else if (c == ' ') {
                shoot(); // Shoot
            }
        }
        update();
        usleep(100000); // Delay for smoothing
    }
    return 0;
}