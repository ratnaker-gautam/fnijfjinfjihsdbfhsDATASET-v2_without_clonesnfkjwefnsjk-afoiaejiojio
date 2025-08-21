//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 25
#define HEIGHT 25
#define NUM_THREADS 4

int maze[HEIGHT][WIDTH];
int thread_mazes[NUM_THREADS][HEIGHT][WIDTH];
int thread_ids[NUM_THREADS];

struct thread_data {
    int thread_id;
    int start_row;
    int end_row;
};

void *generate_maze_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int start_row = data->start_row;
    int end_row = data->end_row;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            thread_mazes[thread_id][i][j] = rand() % 2;
        }
    }

    return NULL;
}

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        data[i].start_row = i * HEIGHT / NUM_THREADS;
        data[i].end_row = (i + 1) * HEIGHT / NUM_THREADS;

        pthread_create(&threads[i], NULL, generate_maze_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = thread_mazes[0][i][j];
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();

    return 0;
}