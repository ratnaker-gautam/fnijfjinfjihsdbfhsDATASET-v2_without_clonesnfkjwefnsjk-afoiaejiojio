//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_DISKS 10

// Structure for passing data between threads
struct v {
    int from_rod;
    int to_rod;
    int top_disk;
};

void move_disk(int n, int from_rod, int to_rod, int aux_rod) {
    if (n == 1) {
        printf("Move disk 1 from rod %d to rod %d\n", from_rod, to_rod);
        return;
    }

    move_disk(n - 1, from_rod, aux_rod, to_rod);

    printf("Move disk %d from rod %d to rod %d\n", n, from_rod, to_rod);

    move_disk(n - 1, aux_rod, to_rod, from_rod);
}

void *runner(void *param) {
    struct v *data = param;

    move_disk(data->top_disk, data->from_rod, data->to_rod, 2 * data->top_disk - 1 - data->from_rod);

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_DISKS];
    struct v data[MAX_DISKS];

    // Initialize data
    for (int i = 0; i < MAX_DISKS; i++) {
        data[i].from_rod = 0;
        data[i].to_rod = 2 * MAX_DISKS - 1 - i;
        data[i].top_disk = MAX_DISKS - 1;
    }

    // Create threads
    for (int i = 0; i < MAX_DISKS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_DISKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}