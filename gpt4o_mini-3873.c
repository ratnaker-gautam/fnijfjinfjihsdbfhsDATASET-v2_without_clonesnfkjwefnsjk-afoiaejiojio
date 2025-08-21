//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX, ghostY;
int foodCount = 0;

// Function to initialize grid and positions
void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Walls
            } else {
                grid[i][j] = EMPTY; 
                if (rand() % 5 == 0) {
                    grid[i][j] = FOOD; // Randomly place food
                    foodCount++;
                }
            }
        }
    }
    
    // Place Pac-Man and Ghost
    pacmanX = WIDTH / 2;
    pacmanY = HEIGHT / 2;
    grid[pacmanY][pacmanX] = PACMAN;
    
    ghostX = rand() % (WIDTH - 2) + 1;
    ghostY = rand() % (HEIGHT - 2) + 1;
    grid[ghostY][ghostX] = GHOST;

    // Random place for ghost if on Pac-Man's position
    while (ghostX == pacmanX && ghostY == pacmanY) {
        ghostX = rand() % (WIDTH - 2) + 1;
        ghostY = rand() % (HEIGHT - 2) + 1;
    }
}

// Function to display the grid
void displayGrid() {
    system("clear"); // Clear the console (works in Linux)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to enable keyboard input without pressing Enter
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

// Function to handle Pac-Man's movement
void movePacman(char direction) {
    grid[pacmanY][pacmanX] = EMPTY; // Clear old position
    if (direction == 'w' && grid[pacmanY - 1][pacmanX] != '#') {
        pacmanY--;
    } else if (direction == 's' && grid[pacmanY + 1][pacmanX] != '#') {
        pacmanY++;
    } else if (direction == 'a' && grid[pacmanY][pacmanX - 1] != '#') {
        pacmanX--;
    } else if (direction == 'd' && grid[pacmanY][pacmanX + 1] != '#') {
        pacmanX++;
    }
    
    // Check for food
    if (grid[pacmanY][pacmanX] == FOOD) {
        foodCount--;
    }

    grid[pacmanY][pacmanX] = PACMAN; // Set new position
}

// Function to move the ghost randomly
void moveGhost() {
    grid[ghostY][ghostX] = EMPTY; // Clear old position
    int move = rand() % 4;
    if (move == 0 && grid[ghostY - 1][ghostX] != '#') {
        ghostY--;
    } else if (move == 1 && grid[ghostY + 1][ghostX] != '#') {
        ghostY++;
    } else if (move == 2 && grid[ghostY][ghostX - 1] != '#') {
        ghostX--;
    } else if (move == 3 && grid[ghostY][ghostX + 1] != '#') {
        ghostX++;
    }
    
    // Check if ghost catches Pac-Man
    if (ghostX == pacmanX && ghostY == pacmanY) {
        printf("Game Over! The ghost caught you!\n");
        exit(0);
    }

    grid[ghostY][ghostX] = GHOST; // Set new position
}

// Main function to run the game
int main() {
    srand(time(NULL));
    initGame();
    
    while (foodCount > 0) {
        displayGrid();
        
        if (kbhit()) {
            char move = getchar();
            movePacman(move);
        }
        
        moveGhost();
        usleep(250000); // Slow down the game loop
    }
    
    printf("Congratulations! You collected all the food!\n");
    return 0;
}