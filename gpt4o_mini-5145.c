//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'
#define WALL '#'

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x, ghost_y;
int score = 0;

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                grid[y][x] = WALL;
            } else {
                grid[y][x] = DOT;
            }
        }
    }
    pacman_x = 1;
    pacman_y = 1;
    ghost_x = WIDTH - 2;
    ghost_y = HEIGHT - 2;
    grid[pacman_y][pacman_x] = PACMAN;
    grid[ghost_y][ghost_x] = GHOST;
}

void draw_grid() {
    system("clear");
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    grid[pacman_y][pacman_x] = DOT; // Clear current position
    if (direction == 'w' && grid[pacman_y - 1][pacman_x] != WALL) {
        pacman_y--;
    } else if (direction == 's' && grid[pacman_y + 1][pacman_x] != WALL) {
        pacman_y++;
    } else if (direction == 'a' && grid[pacman_y][pacman_x - 1] != WALL) {
        pacman_x--;
    } else if (direction == 'd' && grid[pacman_y][pacman_x + 1] != WALL) {
        pacman_x++;
    }
    if (grid[pacman_y][pacman_x] == DOT) {
        score++;
    }
    grid[pacman_y][pacman_x] = PACMAN; // Update new position
}

void move_ghost() {
    // Simple ghost movement: moves towards Pac-Man
    if (ghost_x < pacman_x && grid[ghost_y][ghost_x + 1] != WALL) {
        ghost_x++;
    } else if (ghost_x > pacman_x && grid[ghost_y][ghost_x - 1] != WALL) {
        ghost_x--;
    }
    if (ghost_y < pacman_y && grid[ghost_y + 1][ghost_x] != WALL) {
        ghost_y++;
    } else if (ghost_y > pacman_y && grid[ghost_y - 1][ghost_x] != WALL) {
        ghost_y--;
    }
    if (ghost_x == pacman_x && ghost_y == pacman_y) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
    grid[ghost_y][ghost_x] = GHOST; // Update ghost position
}

int main() {
    initialize_grid();
    while (1) {
        draw_grid();
        if (kbhit()) {
            char ch = getchar();
            move_pacman(ch);
        }
        move_ghost();
        usleep(200000); // Adjust speed
    }
    return 0;
}