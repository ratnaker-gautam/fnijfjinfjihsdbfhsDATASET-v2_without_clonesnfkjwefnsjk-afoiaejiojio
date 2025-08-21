//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_DISKS 3
#define DELAY 200000 // 200ms

// Function prototypes
void *move_tower(void *arg);
void print_tower(int n, char from, char to);

int main() {
    pthread_t threads[NUM_DISKS];

    // Initialize the tower
    int tower[NUM_DISKS];
    for (int i = NUM_DISKS - 1; i >= 0; i--) {
        tower[i] = i;
        print_tower(i+1, 'A', 'C');
        usleep(DELAY);
    }

    // Move the tower from A to C
    for (int i = 0; i < NUM_DISKS; i++) {
        pthread_create(&threads[i], NULL, move_tower, (void*)i);
        usleep(DELAY);
    }

    // Join the threads
    for (int i = 0; i < NUM_DISKS; i++) {
        pthread_join(threads[i], NULL);
        usleep(DELAY);
    }

    return 0;
}

void *move_tower(void *arg) {
    int disk = *(int*)arg;
    char from = 'A';
    char to = 'C';
    char aux = 'B';

    if (disk > 0) {
        from = 'B';
        to = 'A';
    }

    print_tower(disk, from, to);
    usleep(DELAY);

    if (disk > 1) {
        pthread_t thread;
        pthread_create(&thread, NULL, move_tower, (void*)disk-1);
        pthread_join(thread, NULL);
    }

    print_tower(disk, from, to);
    usleep(DELAY);

    if (disk > 0) {
        print_tower(disk-1, aux, to);
        usleep(DELAY);
    }
}

void print_tower(int n, char from, char to) {
    for (int i = 0; i < n; i++) {
        printf("%c ", i+1);
    }
    printf(" -> ");
    for (int i = n-1; i >= 0; i--) {
        printf("%c ", i+1);
    }
    printf("\n");
}