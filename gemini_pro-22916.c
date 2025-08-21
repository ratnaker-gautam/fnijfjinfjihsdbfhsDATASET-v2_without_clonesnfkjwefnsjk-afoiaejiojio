//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

int maze[HEIGHT][WIDTH];

void generate_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    srand(time(NULL));

    int current_x = rand() % WIDTH;
    int current_y = rand() % HEIGHT;

    while (1) {
        int directions[4];

        if (current_x > 0) {
            directions[0] = maze[current_y][current_x - 1];
        } else {
            directions[0] = -1;
        }

        if (current_x < WIDTH - 1) {
            directions[1] = maze[current_y][current_x + 1];
        } else {
            directions[1] = -1;
        }

        if (current_y > 0) {
            directions[2] = maze[current_y - 1][current_x];
        } else {
            directions[2] = -1;
        }

        if (current_y < HEIGHT - 1) {
            directions[3] = maze[current_y + 1][current_x];
        } else {
            directions[3] = -1;
        }

        int direction;
        do {
            direction = rand() % 4;
        } while (directions[direction] != 0);

        if (direction == 0) {
            current_x--;
        } else if (direction == 1) {
            current_x++;
        } else if (direction == 2) {
            current_y--;
        } else if (direction == 3) {
            current_y++;
        }

        maze[current_y][current_x] = 0;

        int count = 0;
        for (int i = 0; i < 4; i++) {
            if (directions[i] != -1) {
                count++;
            }
        }

        if (count == 0) {
            break;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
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