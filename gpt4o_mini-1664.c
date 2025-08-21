//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0

typedef struct {
    int **grid;
    int size;
} Percolation;

Percolation* create_percolation(int n) {
    Percolation *p = malloc(sizeof(Percolation));
    if (p == NULL) {
        fprintf(stderr, "Memory allocation failed for Percolation.\n");
        exit(EXIT_FAILURE);
    }

    p->size = n;
    p->grid = malloc(n * sizeof(int*));
    if (p->grid == NULL) {
        fprintf(stderr, "Memory allocation failed for grid.\n");
        free(p);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        p->grid[i] = malloc(n * sizeof(int));
        if (p->grid[i] == NULL) {
            fprintf(stderr, "Memory allocation failed for row %d.\n", i);
            for (int j = 0; j < i; j++) {
                free(p->grid[j]);
            }
            free(p->grid);
            free(p);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            p->grid[i][j] = BLOCKED;
        }
    }

    return p;
}

void free_percolation(Percolation *p) {
    for (int i = 0; i < p->size; i++) {
        free(p->grid[i]);
    }
    free(p->grid);
    free(p);
}

void open_site(Percolation *p, int row, int col) {
    if (row >= 0 && row < p->size && col >= 0 && col < p->size) {
        p->grid[row][col] = OPEN;
    } else {
        fprintf(stderr, "Attempted to open site out of bounds: (%d, %d)\n", row, col);
    }
}

int is_open(Percolation *p, int row, int col) {
    return (row >= 0 && row < p->size && col >= 0 && col < p->size) ? p->grid[row][col] : BLOCKED;
}

int percolates(Percolation *p) {
    for (int j = 0; j < p->size; j++) {
        if (is_open(p, 0, j)) {
            // BFS or DFS from the top row to check for percolation
            int *visited = calloc(p->size * p->size, sizeof(int));
            if (visited == NULL) {
                fprintf(stderr, "Memory allocation failed for visited array.\n");
                exit(EXIT_FAILURE);
            }

            int stack[p->size * p->size][2];
            int stack_size = 0;

            stack[stack_size][0] = 0;
            stack[stack_size][1] = j;
            stack_size++;

            while (stack_size > 0) {
                stack_size--;
                int x = stack[stack_size][0];
                int y = stack[stack_size][1];

                if (x == p->size - 1) {
                    free(visited);
                    return 1; // Percolates
                }

                visited[x * p->size + y] = 1;

                int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (int d = 0; d < 4; d++) {
                    int new_x = x + directions[d][0];
                    int new_y = y + directions[d][1];

                    if (is_open(p, new_x, new_y) && !visited[new_x * p->size + new_y]) {
                        stack[stack_size][0] = new_x;
                        stack[stack_size][1] = new_y;
                        stack_size++;
                    }
                }
            }
            free(visited);
        }
    }
    return 0; // Does not percolate
}

void print_grid(Percolation *p) {
    for (int i = 0; i < p->size; i++) {
        for (int j = 0; j < p->size; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int size = 5;
    Percolation *p = create_percolation(size);

    for (int i = 0; i < size * size / 2; i++) {
        int row = rand() % size;
        int col = rand() % size;
        open_site(p, row, col);
    }

    printf("Percolation Grid:\n");
    print_grid(p);

    if (percolates(p)) {
        printf("The system does percolate!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    free_percolation(p);
    return 0;
}