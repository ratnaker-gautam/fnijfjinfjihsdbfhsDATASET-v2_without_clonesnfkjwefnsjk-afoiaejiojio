//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10
#define DOT 'o'
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '

char maze[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', 'o', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', 'o', ' ', '#', '#', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', 'o', ' ', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', 'o', ' ', 'o', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', ' ', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', 'o', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

int pacman_x = 1;
int pacman_y = 1;
int ghost_x = 8;
int ghost_y = 8;
int score = 0;

void display_maze() {
    system("clear"); // Clear the terminal for better visual
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == pacman_y && x == pacman_x) {
                putchar(PACMAN);
            } else if (y == ghost_y && x == ghost_x) {
                putchar(GHOST);
            } else {
                putchar(maze[y][x]);
            }
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_ghost() {
    if (ghost_x > pacman_x) {
        ghost_x--;
    } else if (ghost_x < pacman_x) {
        ghost_x++;
    }

    if (ghost_y > pacman_y) {
        ghost_y--;
    } else if (ghost_y < pacman_y) {
        ghost_y++;
    }
}

void move_pacman(char direction) {
    int new_x = pacman_x;
    int new_y = pacman_y;

    if (direction == 'w') new_y--; // Up
    else if (direction == 's') new_y++; // Down
    else if (direction == 'a') new_x--; // Left
    else if (direction == 'd') new_x++; // Right

    if (maze[new_y][new_x] != WALL) {
        if (maze[new_y][new_x] == DOT) {
            score++;
        }
        pacman_x = new_x;
        pacman_y = new_y;
        maze[new_y][new_x] = EMPTY; // Remove the dot after consuming
    }
}

int main() {
    char direction;
    while (1) {
        display_maze();
        if (kbhit()) {
            direction = kbhit();
            if (direction == 'q') {
                printf("Game Over! Final Score: %d\n", score);
                break;
            }
            move_pacman(direction);
        }
        move_ghost();
        usleep(200000); // Sleep for 200ms
    }
    return 0;
}