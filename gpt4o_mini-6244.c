//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: irregular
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
int pacman_x, pacman_y;
int score = 0;

// Function to configure terminal for non-blocking input
void setup_terminal() {
    struct termios newt;
    tcgetattr(0, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
}

// Function to reset terminal to original settings
void reset_terminal() {
    struct termios newt;
    tcgetattr(0, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
}

// Check if a key is pressed
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Initialize the game
void init_game() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    pacman_x = 1; pacman_y = 1;
    grid[pacman_y][pacman_x] = PACMAN;

    // Place some Food
    for(int i=0; i<WIDTH; i+=2) grid[3][i] = FOOD;
}

// Function to print the grid
void print_grid() {
    system("clear"); // Clear the screen (for Linux)
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Handle Pac-Man movement
void move_pacman(char direction) {
    grid[pacman_y][pacman_x] = EMPTY; // Clear Pacman's previous position
    if (direction == 'w' && pacman_y > 0) pacman_y--; // Up
    if (direction == 's' && pacman_y < HEIGHT - 1) pacman_y++; // Down
    if (direction == 'a' && pacman_x > 0) pacman_x--; // Left
    if (direction == 'd' && pacman_x < WIDTH - 1) pacman_x++; // Right
    // Check for Food
    if (grid[pacman_y][pacman_x] == FOOD) {
        score += 10;
    }
    grid[pacman_y][pacman_x] = PACMAN; // Set new position
}

int main() {
    setup_terminal();
    init_game();
    
    char input;
    while(1) {
        print_grid();

        if(kbhit()) {
            input = getchar();
            if(input == 'q') break; // Quit game
            
            move_pacman(input);
        }
        usleep(100000); // Slow down loop
    }

    reset_terminal();
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}