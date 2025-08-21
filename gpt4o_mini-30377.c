//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_HEARTS 10

// Game elements
char paddle[PADDLE_WIDTH + 1] = "======= ";
char hearts[NUM_HEARTS][2];
int heartStatus[NUM_HEARTS];
int score = 0, paddlePos = (WIDTH / 2) - (PADDLE_WIDTH / 2);

// Function to get single character input
char getch() {
    struct termios oldt, newt;
    char c;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return c;
}

// Function to initialize hearts
void initializeHearts() {
    for (int i = 0; i < NUM_HEARTS; i++) {
        hearts[i][0] = (rand() % (WIDTH - 2)) + 1;  // x position
        hearts[i][1] = (rand() % (HEIGHT / 2));      // y position
        heartStatus[i] = 1;
    }
}

// Function to display the game board
void displayBoard() {
    system("clear"); // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x >= paddlePos && x < paddlePos + PADDLE_WIDTH) {
                printf("%c", paddle[x - paddlePos]);
            } else if (heartStatus[y] && x == hearts[y][0] && y == hearts[y][1]) {
                printf("♥");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Win the heart of your beloved!\n");
}

// Function to update the game state after a paddle move
void updateGame(char move) {
    if (move == 'a' && paddlePos > 0) {
        paddlePos--;
    } else if (move == 'd' && paddlePos < WIDTH - PADDLE_WIDTH) {
        paddlePos++;
    }

    for (int i = 0; i < NUM_HEARTS; i++) {
        if (heartStatus[i] && hearts[i][1] == HEIGHT - 2 && 
            hearts[i][0] >= paddlePos && hearts[i][0] < paddlePos + PADDLE_WIDTH) {
            heartStatus[i] = 0; // Heart has been caught
            score++;
        }
    }
}

// Main function to run the game
int main() {
    initializeHearts();
    char move;
    while (1) {
        displayBoard();
        move = getch(); // Get user input
        if (move == 'q') break; // Quit game

        updateGame(move);
        
        // Simulate hearts falling
        for (int i = 0; i < NUM_HEARTS; i++) {
            if (heartStatus[i] && hearts[i][1] < HEIGHT - 1) {
                hearts[i][1]++;
            } else if (heartStatus[i]) {
                heartStatus[i] = 0; // Heart didn't get caught and disappears
            }
        }
    }

    printf("Thank you for playing! Your score: %d\n", score);
    return 0;
}