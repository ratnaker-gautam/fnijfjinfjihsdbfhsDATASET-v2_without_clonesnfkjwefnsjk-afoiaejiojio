//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 2

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX[MAX_GHOSTS], ghostY[MAX_GHOSTS];
int score = 0;

void setup() {
    // Fill the grid with dots and pacman
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                grid[y][x] = '#'; // Walls
            } else {
                grid[y][x] = '.'; // Dots
            }
        }
    }
    pacmanX = 1; pacmanY = 1; // Start position of Pac-Man
    grid[pacmanY][pacmanX] = 'C'; // Place Pac-Man on the grid

    // Place ghosts at random locations
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghostX[i] = rand() % (WIDTH - 2) + 1;
        ghostY[i] = rand() % (HEIGHT - 2) + 1;
        grid[ghostY[i]][ghostX[i]] = 'G'; // Place Ghosts on the grid
    }
}

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void displayGrid() {
    // Show the grid
    clearScreen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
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

void moveGhosts() {
    // Ghost might go left, right, up, or down
    for (int i = 0; i < MAX_GHOSTS; i++) {
        int dir = rand() % 4;
        int newX = ghostX[i], newY = ghostY[i];

        switch (dir) {
            case 0: newY--; break; // Move up
            case 1: newY++; break; // Move down
            case 2: newX--; break; // Move left
            case 3: newX++; break; // Move right
        }

        // Check for wall collisions and update ghost position
        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
            grid[ghostY[i]][ghostX[i]] = '.'; // Clear old position
            ghostX[i] = newX; ghostY[i] = newY; // Update position
            grid[ghostY[i]][ghostX[i]] = 'G'; // Place ghost at new position
        }
    }
}

void movePacman(char direction) {
    int newX = pacmanX, newY = pacmanY;

    switch (direction) {
        case 'w': newY--; break; // Move up
        case 's': newY++; break; // Move down
        case 'a': newX--; break; // Move left
        case 'd': newX++; break; // Move right
    }

    // Check for wall collisions and update Pac-Man's position
    if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
        if (grid[newY][newX] == '.') score++; // Eat a dot
        grid[pacmanY][pacmanX] = '.'; // Clear old position
        pacmanX = newX; pacmanY = newY; // Update position
        grid[pacmanY][pacmanX] = 'C'; // Place Pac-Man at new position
    }
}

int main() {
    setup();
    
    while (1) {
        displayGrid();
        moveGhosts();
        
        if (kbhit()) {
            char ch = getchar();
            movePacman(ch);
        }

        // Clashes are scary - if Pac-Man meets a ghost, the game ends!
        for (int i = 0; i < MAX_GHOSTS; i++) {
            if (pacmanX == ghostX[i] && pacmanY == ghostY[i]) {
                printf("Oh no! The ghost got you! Game Over! Your score: %d\n", score);
                return 0;
            }
        }
        usleep(200000); // Slow down the game loop for fun
    }
    
    return 0;
}