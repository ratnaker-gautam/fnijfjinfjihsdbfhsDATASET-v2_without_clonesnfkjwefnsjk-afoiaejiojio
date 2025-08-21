//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PELLETS 30

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int score = 0;

void initializeGrid() {
    // Fill the grid with walls and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = ' '; // Empty space
            }
        }
    }

    // Populate the grid with pellets
    for (int p = 0; p < PELLETS; p++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (grid[y][x] == ' ') {
            grid[y][x] = 'o'; // Pellet
        }
    }

    // Set initial position of Pac-Man
    pacmanX = WIDTH / 2;
    pacmanY = HEIGHT / 2;
    grid[pacmanY][pacmanX] = 'X'; // Pac-Man
}

void displayGrid() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int time;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    time = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (time > 0) {
        return ch;
    } else {
        return 0;
    }
}

void movePacman(int direction) {
    grid[pacmanY][pacmanX] = ' '; // Clear current position

    // Move Pac-Man based on input direction
    switch (direction) {
        case 'w': // Up
            if (grid[pacmanY - 1][pacmanX] != '#') pacmanY--;
            break;
        case 's': // Down
            if (grid[pacmanY + 1][pacmanX] != '#') pacmanY++;
            break;
        case 'a': // Left
            if (grid[pacmanY][pacmanX - 1] != '#') pacmanX--;
            break;
        case 'd': // Right
            if (grid[pacmanY][pacmanX + 1] != '#') pacmanX++;
            break;
    }

    // Check for pellets
    if (grid[pacmanY][pacmanX] == 'o') {
        score++;
    }

    grid[pacmanY][pacmanX] = 'X'; // Update the new position
}

int main() {
    char input;
    initializeGrid();

    while (1) {
        displayGrid();
        input = kbhit();
        if (input == 'q') {
            printf("Game Over! Final Score: %d\n", score);
            break;
        } else if (input) {
            movePacman(input);
        }
        usleep(100000); // Sleep to control the game speed
    }

    return 0;
}