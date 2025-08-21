//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 1000000

void romeo(int num_iterations) {
    int i;
    for (i = 0; i < num_iterations; i++) {
        printf("But, soft! What light through yonder window breaks?\n");
    }
}

void juliet(int num_iterations) {
    int i;
    for (i = 0; i < num_iterations; i++) {
        printf("It is the east, and Juliet is the sun.\n");
    }
}

int main() {
    int num_threads = 2;
    pthread_t threads[num_threads];
    struct timespec start, end;

    srand(time(NULL));

    printf("In fair Verona, where we lay our scene,\n");
    printf("A pair of star-cross'd lovers take their life;\n");
    printf("Whose misadventured piteous overthrows\n");
    printf("Do with their death bury their parents' strife.\n");
    printf("The fearful passage of their death-mark'd love,\n");
    printf("And the continuance of their parents' rage,\n");
    printf("Which, but their children's end, nought could remove,\n");
    printf("Is now the two hours' traffic of our stage;\n");
    printf("The which if you with patient ears attend,\n");
    printf("What here shall miss, our toil shall strive to mend.\n");

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, (void *)romeo, (void *)i);
        pthread_create(&threads[i], NULL, (void *)juliet, (void *)i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed_time_ms = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;
    printf("The total execution time was %.2f milliseconds.\n", elapsed_time_ms);

    return 0;
}