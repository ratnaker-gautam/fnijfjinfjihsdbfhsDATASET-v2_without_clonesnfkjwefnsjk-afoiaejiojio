//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 4
#define NUM_PAIRS (GRID_SIZE * GRID_SIZE / 2)

int grid[GRID_SIZE][GRID_SIZE];
int revealed[GRID_SIZE][GRID_SIZE];
int pairs_found;

void init_grid() {
    int i, j, k, l, m, n;
    srand(time(NULL));
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = -1;
            revealed[i][j] = 0;
        }
    }
    for (k = 0; k < NUM_PAIRS; k++) {
        i = rand() % GRID_SIZE;
        j = rand() % GRID_SIZE;
        while (grid[i][j] != -1) {
            i = rand() % GRID_SIZE;
            j = rand() % GRID_SIZE;
        }
        grid[i][j] = k;
        l = rand() % GRID_SIZE;
        m = rand() % GRID_SIZE;
        while (grid[l][m] != -1 || (l == i && m == j)) {
            l = rand() % GRID_SIZE;
            m = rand() % GRID_SIZE;
        }
        grid[l][m] = k;
    }
}

void print_grid() {
    int i, j;
    printf("  ");
    for (i = 0; i < GRID_SIZE; i++) {
        printf("%2d ", i + 1);
    }
    printf("\n");
    for (i = 0; i < GRID_SIZE; i++) {
        printf("%2d ", i + 1);
        for (j = 0; j < GRID_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", grid[i][j]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j, k, l, m, n;
    init_grid();
    while (pairs_found < NUM_PAIRS) {
        print_grid();
        printf("Enter two coordinates (e.g. 1 2): ");
        scanf("%d %d", &i, &j);
        i--;
        j--;
        if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
            printf("Invalid coordinates!\n");
        } else if (revealed[i][j]) {
            printf("You already revealed that cell!\n");
        } else {
            revealed[i][j] = 1;
            if (grid[i][j] == grid[k][l]) {
                printf("You found a pair!\n");
                pairs_found++;
            } else {
                printf("Oops, not a match!\n");
            }
            k = i;
            l = j;
        }
    }
    print_grid();
    printf("Congratulations! You found all the pairs!\n");
    return 0;
}