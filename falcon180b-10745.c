//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 50
#define HEIGHT 50
#define THREADS 4
#define DELAY 100
#define MAX_AGE 5
#define NEIGHBOURS 8

typedef struct {
    int x;
    int y;
    int age;
} cell;

cell grid[WIDTH][HEIGHT];
int num_threads;
pthread_t threads[THREADS];

void *update_cells(void *arg) {
    int id = *(int *) arg;
    int start_x = id * WIDTH / num_threads;
    int end_x = (id + 1) * WIDTH / num_threads - 1;

    for (int x = start_x; x <= end_x; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int neighbours = count_neighbours(x, y);

            if (grid[x][y].age == MAX_AGE) {
                if (neighbours < 2) {
                    grid[x][y].age = 0;
                } else if (neighbours > 3) {
                    grid[x][y].age = MAX_AGE;
                } else {
                    grid[x][y].age = MAX_AGE - 1;
                }
            } else if (neighbours == 3) {
                grid[x][y].age++;
            } else {
                grid[x][y].age = 0;
            }
        }
    }

    return NULL;
}

int count_neighbours(int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;

            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += grid[nx][ny].age;
            }
        }
    }

    return count;
}

void init_grid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y].age = rand() % MAX_AGE;
        }
    }
}

int main() {
    srand(time(NULL));

    num_threads = THREADS;

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, update_cells, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}