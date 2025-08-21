//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_THREADS 8

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start;
    Point end;
    int grid[HEIGHT][WIDTH];
    bool found;
} PathfindingTask;

typedef struct {
    PathfindingTask *task;
    int thread_id;
} ThreadData;

sem_t semaphore;

void *pathfinding(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    PathfindingTask *task = data->task;

    Point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    bool visited[HEIGHT][WIDTH] = {false};
    Point stack[WIDTH * HEIGHT];
    int stack_top = -1;

    stack[++stack_top] = task->start;
    visited[task->start.y][task->start.x] = true;

    while (stack_top >= 0) {
        Point current = stack[stack_top--];

        if (current.x == task->end.x && current.y == task->end.y) {
            printf("Path found by thread %d!\n", data->thread_id);
            task->found = true;
            // Exit if found
            break;
        }

        for (int i = 0; i < 4; ++i) {
            Point next = {current.x + directions[i].x, current.y + directions[i].y};

            if (next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT &&
                task->grid[next.y][next.x] == 0 && !visited[next.y][next.x]) {

                stack[++stack_top] = next;
                visited[next.y][next.x] = true;
            }
        }
    }

    sem_post(&semaphore);  // Signal task completion
    return NULL;
}

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;  // Randomly generate obstacles
        }
    }
    // Ensure start and end points are free
    grid[0][0] = 0;
    grid[HEIGHT - 1][WIDTH - 1] = 0;
}

int main() {
    srand(time(NULL));
    sem_init(&semaphore, 0, 0);  // Initialize semaphore

    int grid[HEIGHT][WIDTH];
    PathfindingTask tasks[MAX_THREADS];
    pthread_t threads[MAX_THREADS];

    initialize_grid(grid);

    // Prepare tasks for each thread
    for (int i = 0; i < MAX_THREADS; ++i) {
        tasks[i].start.x = 0;
        tasks[i].start.y = 0;
        tasks[i].end.x = WIDTH - 1;
        tasks[i].end.y = HEIGHT - 1;
        for (int j = 0; j < HEIGHT; j++) {
            for (int k = 0; k < WIDTH; k++) {
                tasks[i].grid[j][k] = grid[j][k];
            }
        }
        tasks[i].found = false;

        ThreadData *data = malloc(sizeof(ThreadData));
        data->task = &tasks[i];
        data->thread_id = i;

        pthread_create(&threads[i], NULL, pathfinding, data);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; ++i) {
        sem_wait(&semaphore);  // Wait for each thread to signal completion
    }

    // Check which thread found the path
    for (int i = 0; i < MAX_THREADS; ++i) {
        if (tasks[i].found) {
            printf("Thread %d found the path\n", i);
            break;
        }
    }

    // Cleanup
    for (int i = 0; i < MAX_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    
    sem_destroy(&semaphore);
    
    return 0;
}