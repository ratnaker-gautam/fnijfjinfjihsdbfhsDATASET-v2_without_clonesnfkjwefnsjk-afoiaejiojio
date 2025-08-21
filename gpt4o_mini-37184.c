//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 20

char screen[HEIGHT][WIDTH+1];
int playerPos = WIDTH / 2;
int invaders[3] = {2, 3, 4}; // Invader rows
int invaderPos[3] = {0};
int invaderDirection = 1; // 1 for right, -1 for left

// Function to clear the screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Function to render the screen
void render() {
    clearScreen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

// Function to initialize the screen
void initScreen() {
    memset(screen, ' ', sizeof(screen));
    for (int y = 0; y < HEIGHT; y++) {
        screen[y][WIDTH] = '\0';
    }
}

// Function to place the player
void placePlayer() {
    screen[HEIGHT-1][playerPos] = '^'; // Player representation
}

// Function to place the invaders
void placeInvaders() {
    for (int i = 0; i < 3; i++) {
        if (invaders[i] < HEIGHT - 1) {
            screen[invaders[i]][invaderPos[i]] = '*'; // Invader representation
        }
    }
}

// Function to update invaders' position
void updateInvaders() {
    for (int i = 0; i < 3; i++) {
        if (invaders[i] < HEIGHT - 1) {
            screen[invaders[i]][invaderPos[i]] = ' ';
            invaderPos[i] += invaderDirection;
            if (invaderPos[i] >= WIDTH - 1 || invaderPos[i] <= 0) {
                invaderDirection *= -1;
                invaders[i] += 1; // Move down
                if (invaders[i] >= HEIGHT - 1) {
                    printf("Game Over!\n");
                    exit(0);
                }
            }
            screen[invaders[i]][invaderPos[i]] = '*'; // Update invader's new position
        }
    }
}

// Simple getch function
int getch() {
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

// Function to handle the input
void input() {
    char ch = getch();
    if (ch == 'a' && playerPos > 0) {
        screen[HEIGHT-1][playerPos] = ' '; // Clear current player position
        playerPos--;
    }
    if (ch == 'd' && playerPos < WIDTH - 1) {
        screen[HEIGHT-1][playerPos] = ' '; // Clear current player position
        playerPos++;
    }
    if (ch == 'q') {
        exit(0); // Quit game on 'q'
    }
}

int main() {
    initScreen();
    placePlayer();
    while(1) {
        render();
        updateInvaders();
        placePlayer();
        input();
        usleep(100000); // Control the speed of the game
    }
    return 0;
}