//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define GRID_SIZE 10
#define NUM_THREADS 4

typedef struct {
    int x, y;
} Node;

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    Node start;
    Node end;
    double **cost;
    pthread_mutex_t *lock;
} AStarData;

double heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void a_star(AStarData *data) {
    int open_set[GRID_SIZE * GRID_SIZE][2], closed_set[GRID_SIZE * GRID_SIZE][2];
    int open_count = 0, closed_count = 0;

    open_set[open_count][0] = data->start.x;
    open_set[open_count][1] = data->start.y;
    open_count++;

    while (open_count > 0) {
        int lowest_index = 0;
        double lowest_cost = INFINITY;

        for (int i = 0; i < open_count; i++) {
            double cost = data->cost[open_set[i][0]][open_set[i][1]];
            if (cost < lowest_cost) {
                lowest_cost = cost;
                lowest_index = i;
            }
        }

        Node current = {open_set[lowest_index][0], open_set[lowest_index][1]};
        if (current.x == data->end.x && current.y == data->end.y) {
            printf("Path found by thread %lu: (%d, %d) to (%d, %d)\n", pthread_self(), data->start.x, data->start.y, current.x, current.y);
            return;
        }

        // Move current from open to closed set
        for (int i = lowest_index; i < open_count - 1; i++) {
            open_set[i][0] = open_set[i + 1][0];
            open_set[i][1] = open_set[i + 1][1];
        }
        open_count--;

        closed_set[closed_count][0] = current.x;
        closed_set[closed_count][1] = current.y;
        closed_count++;

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Skip diagonals
                int nx = current.x + dx;
                int ny = current.y + dy;

                if (nx < 0 || ny < 0 || nx >= GRID_SIZE || ny >= GRID_SIZE || data->grid[nx][ny] == 1) {
                    continue; // Out of bounds or blocked
                }

                // If not in closed set, add to open set
                int found = 0;
                for (int j = 0; j < closed_count; j++) {
                    if (closed_set[j][0] == nx && closed_set[j][1] == ny) {
                        found = 1;
                        break;
                    }
                }

                if (found) continue;

                // Update cost
                double new_cost = heuristic(data->start, (Node){nx, ny}) + heuristic((Node){nx, ny}, data->end);
                pthread_mutex_lock(data->lock);
                if (new_cost < data->cost[nx][ny]) {
                    data->cost[nx][ny] = new_cost;
                    open_set[open_count][0] = nx;
                    open_set[open_count][1] = ny;
                    open_count++;
                }
                pthread_mutex_unlock(data->lock);
            }
        }
    }

    printf("No path found by thread %lu\n", pthread_self());
}

void *thread_func(void *arg) {
    AStarData *data = (AStarData *)arg;
    a_star(data);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_t lock;
    AStarData data;
    
    data.start.x = 0; data.start.y = 0;
    data.end.x = 9; data.end.y = 9;

    // Initialize grid (0 = free, 1 = blocked)
    memset(data.grid, 0, sizeof(data.grid));
    for (int i = 0; i < GRID_SIZE; i++) {
        data.grid[5][i] = 1; // Block middle row
    }

    // Initialize cost and mutex
    data.cost = malloc(GRID_SIZE * sizeof(double *));
    for (int i = 0; i < GRID_SIZE; i++) {
        data.cost[i] = malloc(GRID_SIZE * sizeof(double));
        for (int j = 0; j < GRID_SIZE; j++) {
            data.cost[i][j] = INFINITY;
        }
    }

    pthread_mutex_init(&lock, NULL);
    data.lock = &lock;

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    for (int i = 0; i < GRID_SIZE; i++) {
        free(data.cost[i]);
    }
    free(data.cost);

    return 0;
}