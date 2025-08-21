//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX = 1, pacmanY = 1;
int score = 0;

// Function to set up terminal for non-blocking input
void set_terminal_mode() {
    struct termios newattr;
    tcgetattr(0, &newattr);
    newattr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newattr);
}

// Function to reset terminal to canonical mode
void reset_terminal_mode() {
    struct termios newattr;
    tcgetattr(0, &newattr);
    newattr.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newattr);
}

// Function to get character without pressing Enter
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the game grid
void init_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || y == 0 || x == WIDTH - 1 || y == HEIGHT - 1) {
                grid[y][x] = '#'; // Walls
            } else {
                grid[y][x] = '.'; // Empty space
            }
        }
    }
    grid[3][3] = ' '; // Fruit
    grid[pacmanY][pacmanX] = 'P'; // Pac-Man
}

// Function to display the grid
void display_grid() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

// Function to move Pac-Man
void move_pacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;

    if (grid[newY][newX] != '#') {
        if (grid[newY][newX] == ' ') {
            score++;
        }
        grid[pacmanY][pacmanX] = ' '; // Clear old position
        pacmanX = newX;
        pacmanY = newY;
        grid[pacmanY][pacmanX] = 'P'; // Update Pac-Man position
    }
}

int main() {
    set_terminal_mode();
    init_grid();
    
    while (1) {
        display_grid();
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') break; // Quit on 'q'
            else if (c == 'w') move_pacman(0, -1); // Up
            else if (c == 's') move_pacman(0, 1); // Down
            else if (c == 'a') move_pacman(-1, 0); // Left
            else if (c == 'd') move_pacman(1, 0); // Right
        }
        usleep(100000); // Sleep for a short while
    }
    
    reset_terminal_mode();
    return 0;
}