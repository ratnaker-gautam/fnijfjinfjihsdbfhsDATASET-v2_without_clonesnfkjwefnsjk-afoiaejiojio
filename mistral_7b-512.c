//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int opened[SIZE][SIZE];
} Percolation;

void print_grid(Percolation *p);
int is_valid(int x, int y, int width, int height);
void open_site(Percolation *p, int x, int y);
int percolates(Percolation *p);

int main() {
    Percolation perc;
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            perc.grid[i][j] = 0;
            perc.opened[i][j] = 0;
        }
    }

    open_site(&perc, 0, 0);

    while (percolates(&perc) == 0) {
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (perc.opened[i][j] == 0) {
                    open_site(&perc, i, j);
                    break;
                }
            }
            if (j < SIZE) break;
        }
    }

    print_grid(&perc);

    return 0;
}

void print_grid(Percolation *p) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == -1) printf("   ");
            else printf("%2d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int x, int y, int width, int height) {
    return (x >= 0 && x < width && y >= 0 && y < height);
}

void open_site(Percolation *p, int x, int y) {
    if (is_valid(x, y, SIZE, SIZE) && p->grid[x][y] == 0 && p->opened[x][y] == 0) {
        p->opened[x][y] = 1;

        if (x > 0) open_site(p, x - 1, y);
        if (x < SIZE - 1) open_site(p, x + 1, y);
        if (y > 0) open_site(p, x, y - 1);
        if (y < SIZE - 1) open_site(p, x, y + 1);

        if (x == 0) {
            int i;
            for (i = 0; i < SIZE; i++) {
                if (p->opened[i][0] == 0) {
                    p->grid[i][0] = -1;
                    break;
                }
            }
            if (i < SIZE) {
                open_site(p, i, 0);
            }
        }
    }
}

int percolates(Percolation *p) {
    int i;

    for (i = SIZE - 1; i >= 0; i--) {
        if (p->opened[i][SIZE - 1] == 1) return 1;
    }

    return 0;
}