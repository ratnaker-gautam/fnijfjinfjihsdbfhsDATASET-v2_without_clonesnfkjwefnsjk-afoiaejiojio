//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '
#define DOT '.'
#define NUM_GHOSTS 2

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[NUM_GHOSTS], ghost_y[NUM_GHOSTS];
int dots_collected = 0;

// Function to initialize the game grid
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1 || i == 0 || i == HEIGHT - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = (rand() % 10 < 3) ? DOT : EMPTY;  // Randomly place dots
            }
        }
    }
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    grid[pacman_x][pacman_y] = PACMAN;

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghost_x[i] = rand() % (HEIGHT - 2) + 1; // No walls
        ghost_y[i] = rand() % (WIDTH - 2) + 1; // No walls
        grid[ghost_x[i]][ghost_y[i]] = GHOST;
    }
}

// Function to print the grid
void print_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Dots collected: %d\n", dots_collected);
}

// Function to get character input without waiting for enter key
char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Function to move pacman
void move_pacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;
    
    if (grid[new_x][new_y] != WALL) {
        if (grid[new_x][new_y] == DOT) {
            dots_collected++;
        }
        grid[pacman_x][pacman_y] = EMPTY; // Clear old position
        pacman_x = new_x;
        pacman_y = new_y;
        grid[pacman_x][pacman_y] = PACMAN; // Set new position
    }
}

// Function to move ghosts randomly
void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int dx = (rand() % 3) - 1; // Randomly move -1, 0 or +1
        int dy = (rand() % 3) - 1; // Randomly move -1, 0 or +1
        int new_x = ghost_x[i] + dx;
        int new_y = ghost_y[i] + dy;
        
        if (grid[new_x][new_y] != WALL && grid[new_x][new_y] != PACMAN) {
            grid[ghost_x[i]][ghost_y[i]] = EMPTY; // Clear old position
            ghost_x[i] = new_x;
            ghost_y[i] = new_y;
            grid[ghost_x[i]][ghost_y[i]] = GHOST; // Set new position
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_grid();

    while (1) {
        print_grid();
        
        char move = getch();
        if (move == 'q') break; // Quit game

        switch (move) {
            case 'w': move_pacman(-1, 0); break; // Up
            case 's': move_pacman(1, 0); break;  // Down
            case 'a': move_pacman(0, -1); break; // Left
            case 'd': move_pacman(0, 1); break;  // Right
        }

        move_ghosts(); // Move ghosts each time
    }

    return 0;
}