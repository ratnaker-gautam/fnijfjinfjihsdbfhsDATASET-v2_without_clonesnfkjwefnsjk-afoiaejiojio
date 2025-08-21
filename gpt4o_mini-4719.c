//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_DISKS 5

typedef struct {
    int n;          // number of disks
    char source;   // source peg
    char target;   // target peg
    char auxiliary; // auxiliary peg
} HanoiParams;

void* moveDisks(void* params) {
    HanoiParams* hanoi = (HanoiParams*)params;

    if (hanoi->n == 1) {
        printf("Move disk 1 from %c to %c\n", hanoi->source, hanoi->target);
        return NULL;
    }

    HanoiParams firstMove = { hanoi->n - 1, hanoi->source, hanoi->auxiliary, hanoi->target };
    HanoiParams secondMove = { 1, hanoi->source, hanoi->target, hanoi->auxiliary };
    HanoiParams thirdMove = { hanoi->n - 1, hanoi->auxiliary, hanoi->target, hanoi->source };

    pthread_t thread1, thread2, thread3;

    pthread_create(&thread1, NULL, moveDisks, &firstMove);
    pthread_join(thread1, NULL); // Wait for first move to complete

    printf("Move disk %d from %c to %c\n", hanoi->n, hanoi->source, hanoi->target);

    pthread_create(&thread2, NULL, moveDisks, &secondMove);
    pthread_join(thread2, NULL); // Wait for second move to complete

    pthread_create(&thread3, NULL, moveDisks, &thirdMove);
    pthread_join(thread3, NULL); // Wait for third move to complete

    return NULL;
}

int main() {
    printf("Tower of Hanoi with %d disks:\n", NUM_DISKS);

    HanoiParams params = {NUM_DISKS, 'A', 'C', 'B'};
    pthread_t initialThread;

    pthread_create(&initialThread, NULL, moveDisks, &params);
    pthread_join(initialThread, NULL); // Wait for the initial thread to complete

    printf("All disks moved from A to C successfully!\n");
    return 0;
}