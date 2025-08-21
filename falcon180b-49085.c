//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int start_row, start_col;
int end_row, end_col;

void generate_maze(int row, int col) {
    int count = 0;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    srand(time(NULL));

    while (count < 3) {
        int dir = rand() % 4;
        int new_row = row + directions[dir][0];
        int new_col = col + directions[dir][1];

        if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && maze[new_row][new_col] == 0) {
            maze[row][col] |= (1 << dir);
            maze[new_row][new_col] |= (1 << (dir + 2));
            generate_maze(new_row, new_col);
            count++;
        }
    }
}

void print_maze(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] & 1)
                printf("# ");
            else if (maze[i][j] & 2)
                printf("- ");
            else if (maze[i][j] & 4)
                printf("+ ");
            else
                printf("  ");
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = 0;
        }
    }

    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;

    generate_maze(start_row, start_col);

    print_maze();

    return 0;
}