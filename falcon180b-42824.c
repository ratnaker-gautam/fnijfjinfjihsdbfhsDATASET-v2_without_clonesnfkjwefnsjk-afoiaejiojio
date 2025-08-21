//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LENGTH 10
#define HEIGHT 10

int grid[LENGTH][HEIGHT];
int num_filled = 0;

void init_grid() {
    srand(time(NULL));

    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_filled++;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;

    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    if (count == num_filled) {
        printf("The grid is fully percolated.\n");
        exit(0);
    }

    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                x = i;
                y = j;
                break;
            }
        }
    }

    grid[x][y] = 0;
    num_filled--;

    if (x > 0 && grid[x-1][y] == 1) {
        grid[x-1][y] = 0;
        num_filled--;
    }

    if (x < LENGTH-1 && grid[x+1][y] == 1) {
        grid[x+1][y] = 0;
        num_filled--;
    }

    if (y > 0 && grid[x][y-1] == 1) {
        grid[x][y-1] = 0;
        num_filled--;
    }

    if (y < HEIGHT-1 && grid[x][y+1] == 1) {
        grid[x][y+1] = 0;
        num_filled--;
    }
}

int main() {
    init_grid();
    print_grid();

    int choice;

    do {
        printf("Press 1 to percolate or any other key to exit: ");
        scanf("%d", &choice);

        if (choice == 1) {
            percolate();
            print_grid();
        }
    } while (choice == 1);

    return 0;
}