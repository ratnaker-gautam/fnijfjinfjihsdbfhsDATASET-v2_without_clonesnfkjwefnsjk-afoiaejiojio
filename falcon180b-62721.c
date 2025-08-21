//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_DISKS 10

// structure for passing data between threads
typedef struct {
    int num_disks;
    int from_rod;
    int to_rod;
    int aux_rod;
} thread_data_t;

// function for the thread to execute
void *hanoi(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    // base case: move the top disk
    if (data->num_disks == 1) {
        printf("Move disk 1 from rod %d to rod %d\n", data->from_rod, data->to_rod);
        return NULL;
    }

    // recursive case: move n-1 disks from source to auxiliary rod
    int num_moves = data->num_disks - 1;
    thread_data_t sub_data;
    sub_data.num_disks = num_moves;
    sub_data.from_rod = data->from_rod;
    sub_data.to_rod = data->aux_rod;
    sub_data.aux_rod = data->to_rod;

    pthread_t sub_thread;
    pthread_create(&sub_thread, NULL, hanoi, &sub_data);

    // wait for the sub-thread to finish
    pthread_join(sub_thread, NULL);

    // move the remaining disk
    printf("Move disk %d from rod %d to rod %d\n", data->num_disks, data->from_rod, data->to_rod);

    // print a separator line
    for (int i = 0; i < 50; i++) {
        printf("-");
    }
    printf("\n");

    return NULL;
}

int main() {
    int num_disks;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    // check for invalid input
    if (num_disks < 1 || num_disks > MAX_DISKS) {
        printf("Invalid number of disks\n");
        return 1;
    }

    // initialize the data for the main thread
    thread_data_t data;
    data.num_disks = num_disks;
    data.from_rod = 1;
    data.to_rod = 3;
    data.aux_rod = 2;

    // create the main thread
    pthread_t thread;
    pthread_create(&thread, NULL, hanoi, &data);

    // wait for the main thread to finish
    pthread_join(thread, NULL);

    return 0;
}