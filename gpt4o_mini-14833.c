//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char board[HEIGHT][WIDTH]; // Game board
int playerX, playerY; // Player's position
int score = 0; // Player's score

// Function to configure terminal settings for non-blocking input
void setupTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal to original state
void resetTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= (ICANON | ECHO); // Enable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to check if there are keyboard inputs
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
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the game board
void initializeBoard() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                board[y][x] = '#'; // Wall
            } else {
                board[y][x] = '.'; // Dot
            }
        }
    }
    playerX = 1;
    playerY = 1;
    board[playerY][playerX] = '@'; // Player's start position
}

// Function to display the game board
void displayBoard() {
    system("clear"); // Clear console on Linux
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", board[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

// Function to move the player
void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (board[newY][newX] != '#') { // Check for wall
        if (board[newY][newX] == '.') {
            score++; // Score points for collecting a dot
        }
        board[playerY][playerX] = ' '; // Clear old position
        playerX = newX; // Update player position
        playerY = newY;
        board[playerY][playerX] = '@'; // Update new position
    }
}

// Main game loop
void startGame() {
    char input;
    while (1) {
        displayBoard();
        usleep(100000); // Pause for 100 milliseconds

        if (kbhit()) {
            input = getchar();
            switch (input) {
                case 'w': movePlayer(0, -1); break; // Up
                case 's': movePlayer(0, 1); break;  // Down
                case 'a': movePlayer(-1, 0); break; // Left
                case 'd': movePlayer(1, 0); break;  // Right
                case 'q': return; // Quit the game
            }
        }
    }
}

int main() {
    setupTerminal();
    initializeBoard();
    startGame();
    resetTerminal();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}