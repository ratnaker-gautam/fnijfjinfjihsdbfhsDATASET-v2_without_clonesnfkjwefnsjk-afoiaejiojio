//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#............#.....#",
    "#.####.#####.###.###",
    "#..#........#.....#.",
    "###.###.#####.###.##",
    "#......#.........#.#",
    "#.####.#####.###.###",
    "#..#............#...",
    "#.###.###.#######.##",
    "####################"
};

int pacman_x = 1, pacman_y = 1;
int ghosts[GHOST_COUNT][2] = { {8, 1}, {3, 3} };
int score = 0;

void print_maze() {
    system("clear");
    printf("Score: %d\n", score);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                printf("P");
            } else {
                int ghost = 0;
                for (int g = 0; g < GHOST_COUNT; g++) {
                    if (ghosts[g][0] == y && ghosts[g][1] == x) {
                        printf("G");
                        ghost = 1;
                        break;
                    }
                }
                if (!ghost) {
                    printf("%c", maze[y][x]);
                }
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts() {
    for (int g = 0; g < GHOST_COUNT; g++) {
        int direction = rand() % 4;
        int new_y = ghosts[g][0];
        int new_x = ghosts[g][1];

        switch (direction) {
            case 0: new_y--; break; // Up
            case 1: new_y++; break; // Down
            case 2: new_x--; break; // Left
            case 3: new_x++; break; // Right
        }

        if (maze[new_y][new_x] != '#' && new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
            ghosts[g][0] = new_y;
            ghosts[g][1] = new_x;
        }
    }
}

void update_score() {
    if (maze[pacman_y][pacman_x] == '.') {
        score += 10;
        maze[pacman_y][pacman_x] = ' ';
    }
}

void game_over() {
    printf("Game Over! Your final score is: %d\n", score);
    exit(0);
}

int main() {
    while (1) {
        print_maze();
        if (kbhit()) {
            char move = getchar();
            int new_x = pacman_x, new_y = pacman_y;
            switch (move) {
                case 'w': new_y--; break; // Up
                case 's': new_y++; break; // Down
                case 'a': new_x--; break; // Left
                case 'd': new_x++; break; // Right
            }
            if (maze[new_y][new_x] != '#' && new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
                pacman_x = new_x;
                pacman_y = new_y;
                update_score();
            }
        }
        move_ghosts();
        for (int g = 0; g < GHOST_COUNT; g++) {
            if (ghosts[g][0] == pacman_y && ghosts[g][1] == pacman_x) {
                game_over();
            }
        }
        usleep(100000);
    }
    return 0;
}