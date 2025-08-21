//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10  // Size of the grid

typedef enum { BLOCKED, OPEN } SiteState;

typedef struct {
    SiteState grid[GRID_SIZE][GRID_SIZE];
    int percolates;
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED;
        }
    }
    p->percolates = 0;
}

void print_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == BLOCKED) {
                printf(" . ");
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void check_percolation(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == OPEN) {
            int visited[GRID_SIZE][GRID_SIZE] = {0};
            int stack[GRID_SIZE * GRID_SIZE][2];
            int top = -1;
            stack[++top][0] = 0;
            stack[top][1] = j;
            visited[0][j] = 1;

            while (top != -1) {
                int x = stack[top][0];
                int y = stack[top--][1];

                if (x == GRID_SIZE - 1) {
                    p->percolates = 1;
                    return;
                }

                int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (int d = 0; d < 4; d++) {
                    int new_x = x + directions[d][0];
                    int new_y = y + directions[d][1];
                    if (is_valid(new_x, new_y) && !visited[new_x][new_y] && p->grid[new_x][new_y] == OPEN) {
                        stack[++top][0] = new_x;
                        stack[top][1] = new_y;
                        visited[new_x][new_y] = 1;
                    }
                }
            }
        }
    }
}

void open_random_sites(Percolation *p, int num_sites) {
    for (int n = 0; n < num_sites; n++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        p->grid[x][y] = OPEN;
    }
}

int main() {
    srand(time(NULL));
    Percolation p;
    initialize_grid(&p);

    int num_open_sites = (GRID_SIZE * GRID_SIZE) / 2;  // Example opens half the sites
    open_random_sites(&p, num_open_sites);
    print_grid(&p);

    check_percolation(&p);
    
    if (p.percolates) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}