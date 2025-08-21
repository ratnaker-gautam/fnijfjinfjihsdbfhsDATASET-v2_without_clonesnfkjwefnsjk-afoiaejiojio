//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 3

char grid[HEIGHT][WIDTH] = {
    "####################",
    "#........#........#",
    "#..##....#.....##.#",
    "#........#........#",
    "######.###.######.#",
    "#........#........#",
    "###.#####.######.#.#",
    "#......#........#.#",
    "######..#####..####",
    "####################"
};

int pacman_x = 1, pacman_y = 1;
int ghosts[NUM_GHOSTS][2] = { {3, 3}, {5, 8}, {7, 2} };

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman_y && j == pacman_x) {
                printf("C"); // Pacman
            } else {
                int ghost_found = 0;
                for (int g = 0; g < NUM_GHOSTS; g++) {
                    if (ghosts[g][0] == i && ghosts[g][1] == j) {
                        printf("G"); // Ghost
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printf("%c", grid[i][j]); // Normal grid
                }
            }
        }
        printf("\n");
    }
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

void move_ghosts() {
    for (int g = 0; g < NUM_GHOSTS; g++) {
        int direction = rand() % 4; // Random direction

        int new_x = ghosts[g][1], new_y = ghosts[g][0];

        switch(direction) {
            case 0: new_x++; break; // right
            case 1: new_x--; break; // left
            case 2: new_y++; break; // down
            case 3: new_y--; break; // up
        }

        if (grid[new_y][new_x] != '#') {
            ghosts[g][1] = new_x;
            ghosts[g][0] = new_y;
        }
    }
}

void move_pacman(char direction) {
    int new_x = pacman_x, new_y = pacman_y;

    switch(direction) {
        case 'w': new_y--; break; // up
        case 's': new_y++; break; // down
        case 'a': new_x--; break; // left
        case 'd': new_x++; break; // right
    }

    if (grid[new_y][new_x] != '#') {
        pacman_x = new_x;
        pacman_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    char input;

    while (1) {
        clear_screen();
        draw_grid();
        move_ghosts();

        if (kbhit()) {
            input = getchar();
            if (input == 'q') {
                break; // Quit game on 'q'
            }
            move_pacman(input);
        }

        usleep(200000); // Game Speed
    }

    return 0;
}