//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 10
#define NUM_INVADERS 5

typedef struct {
    int x;
    int y;
} Point;

char screen[HEIGHT][WIDTH + 1]; // +1 for null terminator
Point invaders[NUM_INVADERS];
Point player;
int gameOver = 0;

void initializeGame();
void clearScreen();
void renderScreen();
void updateInvaders();
void drawPlayer();
void drawInvaders();
int getKeyInput();
void handleSignal(int signum);
void gameLoop();

int main() {
    signal(SIGINT, handleSignal);
    initializeGame();
    gameLoop();
    return 0;
}

void initializeGame() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for(int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 5 + 1;
        invaders[i].y = 1;
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape to clear screen
}

void renderScreen() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                screen[i][j] = '^'; // Player
            } else {
                screen[i][j] = ' '; // Empty
            }
            for (int k = 0; k < NUM_INVADERS; k++) {
                if (i == invaders[k].y && j == invaders[k].x) {
                    screen[i][j] = 'X'; // Invader
                }
            }
        }
        screen[i][WIDTH] = '\0'; // Null-terminate the row
        printf("%s\n", screen[i]);
    }
}

void updateInvaders() {
    for(int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].y++;
        if (invaders[i].y >= HEIGHT) {
            gameOver = 1; // If invaders reach the bottom
        }
    }
}

int kbhit() {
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
    
    return (c != EOF) ? c : -1;
}

void handleSignal(int signum) {
    gameOver = 1; // End the game on Ctrl+C
}

void gameLoop() {
    while (!gameOver) {
        renderScreen(); // Draw everything
        updateInvaders(); // Move invaders down

        int key = kbhit();
        if (key != -1) {
            if (key == 'a' && player.x > 0) {
                player.x--; // Move left
            } else if (key == 'd' && player.x < WIDTH - 1) {
                player.x++; // Move right
            }
        }
        
        usleep(200000); // Control game speed
    }
    
    printf("Game Over!\n");
}