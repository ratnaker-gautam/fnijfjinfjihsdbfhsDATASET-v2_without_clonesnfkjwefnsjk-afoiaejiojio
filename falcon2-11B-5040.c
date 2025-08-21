//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4

void *generate_fractal(void *arg);
void *generate_fractal(void *arg) {
    int thread_id = *((int *) arg);
    int max_iterations = 1000;
    int x_size = 1000;
    int y_size = 1000;
    float fractal_scale = 2.0;

    for (int i = 0; i < max_iterations; i++) {
        for (int j = 0; j < y_size; j++) {
            for (int k = 0; k < x_size; k++) {
                if (i < 50) {
                    if (j < 50) {
                        if (k < 50) {
                            printf("M");
                        } else {
                            printf("X");
                        }
                    } else {
                        printf(" ");
                    }
                } else {
                    if (j < 50) {
                        if (k < 50) {
                            printf("M");
                        } else {
                            printf("X");
                        }
                    } else {
                        printf(" ");
                    }
                }
            }
            printf("\n");
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, generate_fractal, (void *) &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}