//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_DISKS 10

// Structure for passing data between threads
typedef struct {
    int from;
    int to;
    int count;
} data_t;

// Function for the thread to execute
void *move_disk(void *arg) {
    data_t *data = (data_t *) arg;
    int from = data->from;
    int to = data->to;
    int count = data->count;

    // Move n-1 disks from from to aux
    if (count > 1) {
        data_t temp_data;
        temp_data.from = from;
        temp_data.to = to == 1? 3 : 1;
        temp_data.count = count - 1;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, move_disk, &temp_data);
        pthread_join(thread_id, NULL);
    }

    // Move the last disk from from to to
    printf("Move disk %d from rod %d to rod %d\n", count, from, to);
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    // Initialize the rods
    int rods[3] = {1, 2, 3};

    // Move n disks from rod 1 to rod 3
    for (int i = n; i > 0; i--) {
        data_t data;
        data.from = 1;
        data.to = 3;
        data.count = i;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, move_disk, &data);
        pthread_join(thread_id, NULL);
    }

    return 0;
}