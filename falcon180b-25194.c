//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_DISK 10

// Structure for passing data between threads
typedef struct {
    int from;
    int to;
} Move;

// Function to be executed by each thread
void *move_disk(void *arg) {
    Move *move = arg;
    int count = 0;

    // Move n disks from rod 'from' to rod 'to'
    while (count < move->from) {
        printf("Move disk %d from rod %d to rod %d\n", count + 1, move->from, move->to);
        count++;
    }

    // Notify main thread that the move is complete
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_DISK];
    Move moves[MAX_DISK];

    // Initialize moves
    int n = 3;
    for (int i = 0; i < n; i++) {
        moves[i].from = 0;
        moves[i].to = 2;
    }

    // Create threads
    for (int i = 0; i < n; i++) {
        pthread_create(&threads[i], NULL, move_disk, &moves[i]);
    }

    // Join threads
    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}