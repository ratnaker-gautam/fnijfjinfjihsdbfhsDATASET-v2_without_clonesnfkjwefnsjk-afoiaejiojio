//MISTRAL-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define S 11
#define E 12
#define W 13
#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

typedef struct {
    int x, y, direction;
} car;

car cars[N * N];
int road[N][N];

void setup() {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            road[i][j] = 0;
        }
    }

    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        cars[i].x = rand() % N;
        cars[i].y = rand() % N;
        cars[i].direction = rand() % 4;
    }
}

void print_cars() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("(%d, %d) %s\n", cars[i].x, cars[i].y,
            (cars[i].direction == NORTH) ? "^" :
            (cars[i].direction == SOUTH) ? "v" :
            (cars[i].direction == EAST) ? ">" : "<");
    }
}

void move_cars() {
    int i, dx[4] = {-1, 1, 1, -1}, dy[4] = {-1, -1, 1, 1};

    for (i = 0; i < 10; i++) {
        int nx = cars[i].x + dx[cars[i].direction],
            ny = cars[i].y + dy[cars[i].direction];

        if (nx < 0 || nx >= N || ny < 0 || ny >= N) {
            cars[i].direction = (cars[i].direction + 1) % 4;
            continue;
        }

        if (road[nx][ny] == 1) {
            cars[i].direction = (cars[i].direction + 1) % 4;
            continue;
        }

        cars[i].x = nx;
        cars[i].y = ny;
    }
}

void simulate(int steps) {
    int i;

    for (i = 0; i < steps; i++) {
        move_cars();
    }
}

int main() {
    int steps;

    setup();
    print_cars();

    printf("Enter number of steps: ");
    scanf("%d", &steps);

    simulate(steps);
    print_cars();

    return 0;
}