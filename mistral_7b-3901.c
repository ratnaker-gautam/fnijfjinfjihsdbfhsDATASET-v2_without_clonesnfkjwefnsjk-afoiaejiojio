//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define SIM_ITER 1000

typedef struct {
    int x, y;
} pos_t;

typedef struct {
    bool grid[WIDTH][HEIGHT];
    bool visited[WIDTH][HEIGHT];
    int num_open;
} perc_t;

void print_grid(perc_t *p) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(p->grid[j][i] ? " . " : " X ");
        }
        printf("\n");
    }
}

bool is_valid(pos_t *p, perc_t *p_data) {
    return p->x >= 0 && p->x < WIDTH && p->y >= 0 && p->y < HEIGHT
        && !p_data->visited[p->x][p->y]
        && p_data->grid[p->x][p->y];
}

bool percolate(pos_t *src, perc_t *p_data) {
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};
    bool drained = false;

    memset(p_data->visited, 0, sizeof(p_data->visited));

    p_data->grid[src->x][src->y] = false;
    p_data->num_open--;
    p_data->visited[src->x][src->y] = true;

    int i;
    for (i = 0; i < 4; i++) {
        pos_t nxt;
        nxt.x = src->x + dx[i];
        nxt.y = src->y + dy[i];
        if (is_valid(&nxt, p_data)) {
            if (percolate(&nxt, p_data)) {
                drained = true;
                break;
            }
        }
    }

    return drained;
}

void simulate(perc_t *p_data) {
    srand(time(NULL));

    int i, j;
    pos_t src;

    for (i = 0; i < SIM_ITER; i++) {
        do {
            src.x = rand() % WIDTH;
            src.y = rand() % HEIGHT;
        } while (!p_data->grid[src.x][src.y]);

        if (percolate(&src, p_data)) {
            printf("Percolation happened in iteration %d\n", i);
            print_grid(p_data);
            break;
        }
    }
}

int main() {
    perc_t p;
    int i, j;

    memset(p.grid, true, sizeof(p.grid));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                p.grid[j][i] = false;
            }
        }
    }

    p.num_open = WIDTH * HEIGHT - 1;

    printf("Initial state:\n");
    print_grid(&p);

    simulate(&p);

    return 0;
}