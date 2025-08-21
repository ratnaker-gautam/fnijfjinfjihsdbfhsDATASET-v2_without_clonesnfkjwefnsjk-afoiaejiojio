//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 2

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#       #         #",
    "# ####### # ##### #",
    "#         #       #",
    "# ####### # ##### #",
    "#       #         #",
    "####### # #########",
    "#         #       #",
    "# ##### ### ##### #",
    "###################"
};

int pacman_x = 1, pacman_y = 1;
int ghosts[NUM_GHOSTS][2] = { {2, 3}, {3, 4} }; 

struct termios original_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &original_termios);
    atexit(disableRawMode);
    struct termios raw = original_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

bool moveCharacter(int *x, int *y, int dx, int dy) {
    if (maze[*y + dy][*x + dx] != '#') {
        *x += dx;
        *y += dy;
        return true;
    }
    return false;
}

void moveGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int dx = (pacman_x - ghosts[i][0]) / abs(pacman_x - ghosts[i][0]);
        int dy = (pacman_y - ghosts[i][1]) / abs(pacman_y - ghosts[i][1]);

        if (abs(pacman_x - ghosts[i][0]) > abs(pacman_y - ghosts[i][1])) {
            if (maze[ghosts[i][1]][ghosts[i][0] + dx] != '#') {
                ghosts[i][0] += dx;
            } else if (maze[ghosts[i][1] + dy][ghosts[i][0]] != '#') {
                ghosts[i][1] += dy;
            }
        } else {
            if (maze[ghosts[i][1] + dy][ghosts[i][0]] != '#') {
                ghosts[i][1] += dy;
            } else if (maze[ghosts[i][1]][ghosts[i][0] + dx] != '#') {
                ghosts[i][0] += dx;
            }
        }
    }
}

void printMaze() {
    system("clear");
    printf("Use WASD to move (W=up, A=left, S=down, D=right). Try to escape the ghosts!\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y)
                printf("P"); // Pac-Man
            else {
                bool ghost_present = false;
                for (int i = 0; i < NUM_GHOSTS; i++) {
                    if (x == ghosts[i][0] && y == ghosts[i][1]) {
                        printf("G"); // Ghost
                        ghost_present = true;
                        break;
                    }
                }
                if (!ghost_present) {
                    printf("%c", maze[y][x]);
                }
            }
        }
        printf("\n");
    }
}

int getInput() {
    int c = getchar();
    return c;
}

int main() {
    enableRawMode();
    char input;

    while (true) {
        printMaze();
        input = getInput();

        switch (input) {
            case 'w': moveCharacter(&pacman_x, &pacman_y, 0, -1); break;
            case 's': moveCharacter(&pacman_x, &pacman_y, 0, 1); break;
            case 'a': moveCharacter(&pacman_x, &pacman_y, -1, 0); break;
            case 'd': moveCharacter(&pacman_x, &pacman_y, 1, 0); break;
            case 'q': exit(0); // Quit the game
        }

        moveGhosts();

        // Game Over Condition
        for (int i = 0; i < NUM_GHOSTS; i++) {
            if (pacman_x == ghosts[i][0] && pacman_y == ghosts[i][1]) {
                printf("Caught by a ghost! Game Over!\n");
                exit(0);
            }
        }
    }

    return 0;
}