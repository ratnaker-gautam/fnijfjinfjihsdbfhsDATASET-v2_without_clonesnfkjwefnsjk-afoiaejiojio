//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_DISKS 5

typedef struct {
    int from;
    int to;
    int top;
} Move;

void *move_disk(void *arg) {
    Move *move = arg;
    int num_disks = NUM_DISKS;
    int i;

    for (i = num_disks - 1; i >= 0; i--) {
        if (i!= move->from && i!= move->to) {
            printf("Move disk %d from %d to %d\n", i, move->from, move->to);
        }
    }

    if (move->from!= move->to) {
        printf("Move disk %d from %d to %d\n", move->from, move->from, move->to);
    }

    pthread_exit(0);
}

void solve_tower(int n, int from, int to, int top) {
    if (n == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        return;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, move_disk, (void *)&(Move){.from = from,.to = to,.top = top});
    pthread_join(thread_id, NULL);

    char temp = from;
    from = to;
    to = top;
    top = temp;

    solve_tower(n - 1, from, to, top);
}

int main() {
    solve_tower(NUM_DISKS, 0, 2, 3);
    return 0;
}