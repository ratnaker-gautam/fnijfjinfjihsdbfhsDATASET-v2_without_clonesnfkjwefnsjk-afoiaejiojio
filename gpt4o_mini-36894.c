//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define DOT 'o'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int score = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0) { // Place a dot with a 20% probability
                grid[i][j] = DOT;
            } else {
                grid[i][j] = EMPTY;
            }
        }
    }
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    grid[pacman_x][pacman_y] = PACMAN;
}

void print_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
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

void move_pacman(int dx, int dy) {
    grid[pacman_x][pacman_y] = EMPTY; // Clear current position
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    // Check bounds
    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        pacman_x = new_x;
        pacman_y = new_y;
        if (grid[pacman_x][pacman_y] == DOT) {
            score += 10; // Increase score
        }
        grid[pacman_x][pacman_y] = PACMAN; // Update position
    }
}

int main() {
    srand(time(0));
    init_grid();
    
    while (1) {
        print_grid();
        usleep(100000); // Sleep for 0.1 seconds
        if (kbhit()) {
            char ch = getchar();
            switch (ch) {
                case 'w': move_pacman(-1, 0); break; // Up
                case 's': move_pacman(1, 0); break; // Down
                case 'a': move_pacman(0, -1); break; // Left
                case 'd': move_pacman(0, 1); break; // Right
                case 'q': // Quit
                    printf("Thanks for playing! Final Score: %d\n", score);
                    return 0;
            }
        }
    }
    return 0;
}