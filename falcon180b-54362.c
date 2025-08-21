//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DISKS 10
#define DELAY 50

void display_tower(int tower[], int n) {
    printf("Tower of Hanoi:\n");
    for (int i = 0; i < n; i++) {
        printf("Disk %d is on peg %d\n", tower[i], i + 1);
    }
}

void move_disk(int tower[], int from, int to) {
    printf("Move disk %d from peg %d to peg %d\n", tower[from], from + 1, to + 1);
    tower[to] = tower[from];
    tower[from] = 0;
}

int main() {
    srand(time(NULL));
    int tower[NUM_DISKS];
    for (int i = 0; i < NUM_DISKS; i++) {
        tower[i] = i + 1;
    }

    printf("The initial tower of Hanoi:\n");
    display_tower(tower, NUM_DISKS);

    int from = rand() % NUM_DISKS;
    int to = rand() % NUM_DISKS;

    while (from!= to) {
        int tmp = from;
        from = to;
        to = tmp;

        if (from > to) {
            for (int i = NUM_DISKS - 1; i >= to; i--) {
                move_disk(tower, i, to);
            }
            move_disk(tower, from, to);
        } else {
            move_disk(tower, from, to);
        }

        printf("\n");
        fflush(stdout);
        usleep(DELAY * 1000);
    }

    printf("\n");
    display_tower(tower, NUM_DISKS);

    return 0;
}