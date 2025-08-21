//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT '*'
#define PACMAN 'P'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1; // starting position
int score = 0;

// Function to initialize the game grid with dots
void init_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 && y % 2 == 0) {
                grid[y][x] = DOT;
            } else {
                grid[y][x] = EMPTY;
            }
        }
    }
    grid[pacman_y][pacman_x] = PACMAN; // place Pac-Man in the grid
}

// Function to print the game grid
void print_grid() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Function to get a character from stdin without waiting for Enter key
int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt); // get current terminal attributes
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // set new terminal attributes
    ch = getchar(); // read a character
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // restore old attributes
    return ch; // return the character
}

// Function to handle Pac-Man movement
void move_pacman(int dx, int dy) {
    grid[pacman_y][pacman_x] = EMPTY; // clear current position
    
    pacman_x = (pacman_x + dx + WIDTH) % WIDTH; // wrap around horizontally
    pacman_y = (pacman_y + dy + HEIGHT) % HEIGHT; // wrap around vertically
    
    // Check if there's a dot to collect
    if (grid[pacman_y][pacman_x] == DOT) {
        score += 10; // increase the score
    }
    
    grid[pacman_y][pacman_x] = PACMAN; // set new Pac-Man position
}

int main() {
    init_grid();

    while (1) {
        print_grid();
        int input = getch();
        
        // Handle user's key input
        switch (input) {
            case 'w': // move up
                move_pacman(0, -1);
                break;
            case 's': // move down
                move_pacman(0, 1);
                break;
            case 'a': // move left
                move_pacman(-1, 0);
                break;
            case 'd': // move right
                move_pacman(1, 0);
                break;
            case 'q': // quit the game
                printf("Game Over! Your final score: %d\n", score);
                return 0;
        }
    }
    
    return 0;
}