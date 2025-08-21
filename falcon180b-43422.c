//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 5

// Structure for passing data between threads
struct v {
    int from;
    int to;
    int value;
};

// Function to be executed by each thread
void *runner(void *param) {
    struct v *data = (struct v *) param;
    int from = data->from;
    int to = data->to;
    int value = data->value;

    // Move the disk from the source to the destination
    printf("Moving disk %d from %d to %d\n", value, from, to);

    // Wait for 1 second
    sleep(1);

    // Signal completion of the move
    pthread_exit(0);
}

int main() {
    pthread_t thread_id[MAX];
    int tower[MAX][3] = {{1, 3, 0}, {2, 0, 1}, {0, 1, 2}};
    int i, j, k, n;

    // Create threads for each move
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX - 1; j++) {
            for (k = 0; k < MAX - j - 1; k++) {
                if (tower[j][k] > tower[j + 1][k]) {
                    struct v data;
                    data.from = j + 1;
                    data.to = j;
                    data.value = tower[j + 1][k];
                    pthread_create(&thread_id[n], NULL, runner, (void *)&data);
                    n++;
                }
            }
        }
    }

    // Join all threads
    for (i = 0; i < MAX; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}