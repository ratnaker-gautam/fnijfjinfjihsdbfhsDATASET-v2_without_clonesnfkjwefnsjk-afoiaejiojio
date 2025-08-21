//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 5
#define M 5
#define MAX_VEHICLES 50
#define TRUE 1
#define FALSE 0

typedef struct {
    int x, y;
} point;

typedef struct {
    point location;
    char status;
} vehicle;

vehicle grid[N][M];
int num_vehicles = 0;

void print_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (grid[i][j].status == 'F') {
                printf(".__.");
            } else {
                printf(" %c ", grid[i][j].status);
            }
        }
        printf("\n");
    }
}

void add_vehicle(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < M && grid[x][y].status == 'F') {
        grid[x][y].status = 'C';
        num_vehicles++;
    }
}

void remove_vehicle(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < M && grid[x][y].status == 'C') {
        grid[x][y].status = 'F';
        num_vehicles--;
    }
}

void move_vehicle(int x, int y, int dx, int dy) {
    if (x + dx >= 0 && x + dx < N && y + dy >= 0 && y + dy < M && grid[x + dx][y + dy].status == 'F') {
        remove_vehicle(x, y);
        add_vehicle(x + dx, y + dy);
    }
}

void simulate() {
    int i, j, dx, dy, count = 0;
    point target;
    srand(time(NULL));

    while (num_vehicles > 0) {
        for (i = 0; i < num_vehicles; i++) {
            target.x = rand() % N;
            target.y = rand() % M;

            dx = grid[target.x][target.y].location.x - target.x;
            dy = grid[target.x][target.y].location.y - target.y;

            if (dx != 0) {
                move_vehicle(grid[0][0].location.x, grid[0][0].location.y, dx / abs(dx), dy / abs(dy));
                count++;
                break;
            }
        }

        if (count == 0) {
            int x, y;
            do {
                x = rand() % N;
                y = rand() % M;
            } while (grid[x][y].status != 'F');

            add_vehicle(x, y);
            count = 1;
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            grid[i][j].location.x = i;
            grid[i][j].location.y = j;
            grid[i][j].status = 'F';
        }
    }

    grid[0][0].status = 'S';

    print_grid();

    simulate();

    print_grid();

    return 0;
}