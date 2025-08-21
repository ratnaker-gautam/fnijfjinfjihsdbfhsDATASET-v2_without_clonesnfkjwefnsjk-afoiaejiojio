//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH] = {
    "###################",
    "#.................#",
    "#.###.###.#######.#",
    "#.................#",
    "#.###.#####.###.###",
    "#.......#.........#",
    "#######.#####.####.#",
    "#.................#",
    "#.#####.#####.###.#",
    "#.................#",
    "###################"
};

int pacman_x = 1, pacman_y = 1;
int ghost_x = 5, ghost_y = 5;
int score = 0;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                printf("C");
            } else if (x == ghost_x && y == ghost_y) {
                printf("G");
            } else {
                printf("%c", grid[y][x]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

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

void handle_input() {
    if (kbhit()) {
        char input = getchar();
        int new_x = pacman_x;
        int new_y = pacman_y;

        if (input == 'w') new_y--;
        if (input == 's') new_y++;
        if (input == 'a') new_x--;
        if (input == 'd') new_x++;

        if (grid[new_y][new_x] != '#' && grid[new_y][new_x] != 0) {
            pacman_x = new_x;
            pacman_y = new_y;

            if (grid[new_y][new_x] == '.') {
                score++;
                grid[new_y][new_x] = ' '; // eat pellet
            }
        }
    }
}

void move_ghost() {
    if (ghost_x < pacman_x) ghost_x++;
    else if (ghost_x > pacman_x) ghost_x--;

    if (ghost_y < pacman_y) ghost_y++;
    else if (ghost_y > pacman_y) ghost_y--;
}

int main() {
    while (1) {
        draw();
        handle_input();
        move_ghost();
        
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }
        usleep(200000); // Slight delay
    }
    return 0;
}