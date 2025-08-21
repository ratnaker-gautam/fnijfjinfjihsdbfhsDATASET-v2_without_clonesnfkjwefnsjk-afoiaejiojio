//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define THREADS 4

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

int direction[4][2] = {
    {0, 1},  // East
    {1, 0},  // South
    {0, -1}, // West
    {-1, 0}  // North
};

pthread_mutex_t lock;

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#'; // Set all walls
            visited[i][j] = 0; // Set all cells as unvisited
        }
    }
}

void sleep_random() {
    usleep(rand() % 100000); // Sleep for up to 100ms
}

void carve_path(int y, int x) {
    int dir_order[4] = {0, 1, 2, 3}; // Store directions

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dir_order[i];
        dir_order[i] = dir_order[j];
        dir_order[j] = temp;
    }

    visited[y][x] = 1; // Mark current cell as visited
    maze[y][x] = ' '; // Carve the path

    for (int i = 0; i < 4; i++) {
        int d = dir_order[i];
        int ny = y + direction[d][0] * 2;
        int nx = x + direction[d][1] * 2;

        if (ny > 0 && ny < HEIGHT && nx > 0 && nx < WIDTH && !visited[ny][nx]) {
            // Carve through the wall
            maze[y + direction[d][0]][x + direction[d][1]] = ' ';
            carve_path(ny, nx);
        }
    }
}

void* thread_function(void* arg) {
    int thread_id = *(int*)arg;

    int start_y = (HEIGHT / THREADS) * thread_id;
    int start_x = (WIDTH / THREADS) * thread_id;

    // Generate maze for the current section
    if (start_y < HEIGHT && start_x < WIDTH) {
        pthread_mutex_lock(&lock);
        carve_path(start_y, start_x);
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[THREADS];
    int thread_ids[THREADS];

    srand(time(NULL));
    initialize_maze();
    pthread_mutex_init(&lock, NULL);

    // Create threads
    for (int i = 0; i < THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    // Join threads
    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    print_maze();

    return 0;
}