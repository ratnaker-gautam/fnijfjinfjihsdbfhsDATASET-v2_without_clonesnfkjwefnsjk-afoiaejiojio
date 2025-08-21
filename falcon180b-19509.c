//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 1000
#define NUM_COLS 1000

int starfield[NUM_ROWS][NUM_COLS];
int num_stars = 0;

struct thread_data {
    int row;
    int col;
    int num_stars_to_generate;
};

void *generate_stars(void *data) {
    struct thread_data *td = (struct thread_data *) data;
    int row = td->row;
    int col = td->col;
    int num_stars_to_generate = td->num_stars_to_generate;

    for (int i = 0; i < num_stars_to_generate; i++) {
        starfield[row][col] = 1;
        num_stars++;
        col++;
        if (col >= NUM_COLS) {
            row++;
            col = 0;
        }
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            starfield[i][j] = 0;
        }
    }

    num_stars = 0;

    for (i = 0; i < NUM_THREADS; i++) {
        struct thread_data td;
        td.row = i * NUM_ROWS / NUM_THREADS;
        td.col = 0;
        td.num_stars_to_generate = NUM_ROWS / NUM_THREADS;

        pthread_create(&threads[i], NULL, generate_stars, &td);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Number of stars: %d\n", num_stars);

    return 0;
}