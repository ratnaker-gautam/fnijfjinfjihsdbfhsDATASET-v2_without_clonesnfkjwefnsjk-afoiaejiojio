//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define ROWS 20
    #define COLS 40

    typedef struct {
        int x;
        int y;
    } position_t;

    int maze[ROWS][COLS];

    void generate_maze(void) {
        int i, j;
        position_t current, next;

        current.x = 0;
        current.y = 0;

        while (1) {
            maze[current.x][current.y] = 1;

            next.x = rand() % 3 - 1;
            next.y = rand() % 3 - 1;

            if (next.x != 0 && next.y != 0) {
                current.x += next.x;
                current.y += next.y;
            }

            if (current.x < 0 || current.x >= ROWS || current.y < 0 || current.y >= COLS) {
                break;
            }
        }
    }

    void print_maze(void) {
        int i, j;

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (maze[i][j] == 1) {
                    printf(" ");
                } else {
                    printf("X");
                }
            }
            printf("\n");
        }
    }

    int main(void) {
        srand(time(NULL));
        generate_maze();
        print_maze();
        return 0;
    }