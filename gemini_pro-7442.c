//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  10
#define HEIGHT 10

int maze[HEIGHT][WIDTH];

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    int x = 0;
    int y = 0;

    while (1) {
        if (maze[y][x] == 0) {
            maze[y][x] = 1;
            int directions[4] = {0, 1, 2, 3};

            while (1) {
                int direction = directions[rand() % 4];

                if (direction == 0 && y > 0 && maze[y - 1][x] == 0) {
                    y--;
                    break;
                } else if (direction == 1 && x < WIDTH - 1 && maze[y][x + 1] == 0) {
                    x++;
                    break;
                } else if (direction == 2 && y < HEIGHT - 1 && maze[y + 1][x] == 0) {
                    y++;
                    break;
                } else if (direction == 3 && x > 0 && maze[y][x - 1] == 0) {
                    x--;
                    break;
                } else {
                    directions[direction] = directions[3];
                    directions[3] = direction;
                }
            }
        } else {
            x = 0;
            y = 0;
        }

        if (maze[y][x] == 1) {
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (maze[i][j] == 0) {
                        break;
                    }

                    if (j == WIDTH - 1) {
                        break;
                    }
                }

                if (i == HEIGHT - 1) {
                    break;
                }
            }

            if (maze[y][x] == 1) {
                break;
            }
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }

        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();

    return 0;
}