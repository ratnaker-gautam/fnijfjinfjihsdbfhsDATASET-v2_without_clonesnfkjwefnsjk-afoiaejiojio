//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void draw_maze(char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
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
    srand(time(NULL));
    char maze[ROWS][COLS];

    // Initialize maze with walls
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 1;
        }
    }

    // Carve out rooms and hallways
    int num_rooms = rand() % 3 + 2;
    int room_size = rand() % 3 + 2;

    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        for (int j = 0; j < room_size; j++) {
            for (int k = 0; k < room_size; k++) {
                maze[x + j][y + k] = 0;
            }
        }
    }

    // Connect rooms with hallways
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                int count = 0;
                while (count < 4 && (i + count < ROWS && j + count < COLS && maze[i + count][j + count] == 1)) {
                    count++;
                }

                if (count == 4) {
                    maze[i][j] = 0;
                }
            }
        }
    }

    draw_maze(maze);

    return 0;
}