//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define INITIAL_PLAYER_X 1
#define INITIAL_PLAYER_Y 1
#define PELLET_COUNT 5

char grid[HEIGHT][WIDTH];
int playerX = INITIAL_PLAYER_X;
int playerY = INITIAL_PLAYER_Y;

// Function to configure terminal settings for non-blocking keyboard input
void configureTerminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to get keyboard input without waiting for Enter
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char c;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &c, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return r > 0 ? c : 0;
}

// Function to initialize the game grid
void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Place pellets
    for (int i = 0; i < PELLET_COUNT; i++) {
        int x = rand() % (WIDTH - 2) + 1; // Avoid walls
        int y = rand() % (HEIGHT - 2) + 1; // Avoid walls
        grid[y][x] = '.';
    }

    grid[playerY][playerX] = '@'; // Player representation
}

// Function to print the game grid
void printGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function for handling player movement
void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    // Boundaries checking
    if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
        if (grid[newY][newX] == '.') {
            // If the player collects a pellet
            grid[newY][newX] = ' ';
        }
        // Update the player position
        grid[playerY][playerX] = ' ';
        playerX = newX;
        playerY = newY;
        grid[playerY][playerX] = '@'; // Update player position in grid
    }
}

// Main game loop
int main() {
    char input;
    srand(time(NULL));
    configureTerminal();
    initializeGrid();
    
    while (1) {
        printGrid();
        if (kbhit()) {
            input = kbhit();
            switch (input) {
                case 'w': movePlayer(0, -1); break; // Up
                case 's': movePlayer(0, 1); break;  // Down
                case 'a': movePlayer(-1, 0); break; // Left
                case 'd': movePlayer(1, 0); break;  // Right
                case 'q': // Quit
                    printf("Exiting game...\n");
                    return 0;
                default: break;
            }
        }
        usleep(100000); // Sleep for a short period to control game speed
    }

    return 0;
}