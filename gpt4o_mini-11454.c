//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define DOT '.'
#define EMPTY ' '
#define WALL '#'

char grid[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1;
int score = 0;

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH-1 || y == 0 || y == HEIGHT-1) {
                grid[y][x] = WALL; // Create walls
            } else {
                grid[y][x] = DOT; // Place dots
            }
        }
    }
    grid[pacman_y][pacman_x] = PACMAN; // Place Pac-Man
}

void print_grid() {
    system("clear");  // For Linux, this clears the terminal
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

void move_pacman(char direction) {
    int new_x = pacman_x, new_y = pacman_y;

    switch (direction) {
        case 'w': new_y--; break; // Move up
        case 's': new_y++; break; // Move down
        case 'a': new_x--; break; // Move left
        case 'd': new_x++; break; // Move right
    }

    if (grid[new_y][new_x] != WALL) {
        pacman_x = new_x;
        pacman_y = new_y;

        if (grid[pacman_y][pacman_x] == DOT) {
            score += 10; // Increment score when eating dot
        }
    }
    grid[pacman_y][pacman_x] = PACMAN; // Update Pac-Man position in grid
}

int main() {
    initialize_grid();
    
    while (1) {
        print_grid();
        usleep(200000); // Sleep for a short time to control speed

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break; // Exit the game
            move_pacman(ch);
        }
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}