//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

void generate_maze(char maze[ROWS][COLS]);
void print_maze(char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);

    return 0;
}

void generate_maze(char maze[ROWS][COLS]) {
    int start_row = rand() % ROWS;
    int start_col = rand() % COLS;

    maze[start_row][start_col] = 'S';

    int dir = rand() % 4;
    int row = start_row;
    int col = start_col;

    while (dir!= 0) {
        switch (dir) {
            case 0:
                row--;
                break;
            case 1:
                col++;
                break;
            case 2:
                row++;
                break;
            case 3:
                col--;
                break;
        }

        if (row >= 0 && row < ROWS && col >= 0 && col < COLS && maze[row][col] == '#') {
            maze[row][col] = '.';
            dir = rand() % 4;
        } else {
            dir = 0;
        }
    }
}

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}