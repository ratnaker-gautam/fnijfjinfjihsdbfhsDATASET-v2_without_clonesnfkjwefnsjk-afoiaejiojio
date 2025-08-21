//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define SITES_COUNT (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

bool sites[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
int num_connected_components;
Point stack[SITES_COUNT];
int top = -1;

bool is_valid_point(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(sites[j][i] ? "#" : ".");
        }
        printf("\n");
    }
}

void print_connected_component(int x, int y) {
    stack[++top] = (Point){x, y};
    visited[x][y] = true;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx || dy) {
                int nx = x + dx, ny = y + dy;
                if (is_valid_point(nx, ny) && !visited[nx][ny] && sites[nx][ny]) {
                    print_connected_component(nx, ny);
                }
            }
        }
    }
}

void simulate_percolation() {
    srand(time(NULL));

    for (int i = 0; i < SITES_COUNT; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        sites[x][y] = true;

        if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
            printf("Border site at (%d, %d)\n", x, y);
            continue;
        }

        int neighbors = 0;
        if (sites[x - 1][y]) ++neighbors;
        if (sites[x + 1][y]) ++neighbors;
        if (sites[x][y - 1]) ++neighbors;
        if (sites[x][y + 1]) ++neighbors;

        if (neighbors < 2) {
            sites[x][y] = false;
            --i;
            continue;
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (sites[j][i]) {
                num_connected_components++;
                print_connected_component(j, i);
            }
        }
    }
}

int main() {
    memset(sites, 0, sizeof sites);
    memset(visited, 0, sizeof visited);

    simulate_percolation();

    printf("\nNumber of connected components: %d\n", num_connected_components);
    print_grid();

    return 0;
}