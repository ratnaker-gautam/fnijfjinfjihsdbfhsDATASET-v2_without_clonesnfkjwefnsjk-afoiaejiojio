//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5 // Size of the grid
#define OPEN 'O'
#define BLOCKED 'X'

typedef struct {
    char grid[N][N];
    int connected[N][N];
} Percolation;

void initialize_grid(Percolation *p) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            p->grid[i][j] = BLOCKED;
            p->connected[i][j] = 0;
        }
    }
}

void print_grid(Percolation *p) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf("%c ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N);
}

void open_site(Percolation *p, int x, int y) {
    if (is_valid(x, y) && p->grid[x][y] == BLOCKED) {
        p->grid[x][y] = OPEN;
        printf("Opening site (%d, %d)\n", x, y);
    } else {
        printf("Invalid site or already open!\n");
    }
}

int check_percolation(Percolation *p) {
    for(int col = 0; col < N; col++) {
        if (p->grid[0][col] == OPEN) {
            p->connected[0][col] = 1;
        }
    }

    for(int row = 0; row < N; row++) {
        for(int col = 0; col < N; col++) {
            if (p->grid[row][col] == OPEN) {
                if (is_valid(row-1, col) && p->connected[row-1][col]) {
                    p->connected[row][col] = 1;
                }
                if (is_valid(row+1, col) && p->connected[row+1][col]) {
                    p->connected[row][col] = 1;
                }
                if (is_valid(row, col-1) && p->connected[row][col-1]) {
                    p->connected[row][col] = 1;
                }
                if (is_valid(row, col+1) && p->connected[row][col+1]) {
                    p->connected[row][col] = 1;
                }
            }
        }
    }

    for (int col = 0; col < N; col++) {
        if (p->connected[N-1][col]) {
            return 1; // System percolates
        }
    }
    return 0; // System does not percolate
}

int main() {
    Percolation p;
    initialize_grid(&p);
    srand(time(NULL));
    int x, y;

    while (1) {
        printf("Current Grid State:\n");
        print_grid(&p);
        
        printf("Enter coordinates to open a site (x y) or -1 -1 to exit: ");
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1) {
            break;
        }
        
        open_site(&p, x, y);
        if (check_percolation(&p)) {
            printf("The system percolates!\n");
            break;
        }
    }
    printf("Final Grid State:\n");
    print_grid(&p);
    return 0;
}