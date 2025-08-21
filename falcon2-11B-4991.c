//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ROWS 25
#define MAX_COLUMNS 80

struct spaceship {
    int row;
    int column;
    char direction;
    char status;
};

struct spaceship spaceship[MAX_ROWS][MAX_COLUMNS];

void init_spaceship(int row, int column, char direction, char status) {
    spaceship[row][column].row = row;
    spaceship[row][column].column = column;
    spaceship[row][column].direction = direction;
    spaceship[row][column].status = status;
}

void print_spaceship(int row, int column, char direction, char status) {
    printf("%c (%d,%d)\n", direction, row, column);
}

int main() {
    int rows = 5;
    int columns = 5;
    char direction = 'E';
    char status = 'S';

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            init_spaceship(i, j, direction, status);
        }
    }

    printf("Initialized spaceship grid.\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            print_spaceship(i, j, direction, status);
        }
    }

    printf("\n");

    return 0;
}