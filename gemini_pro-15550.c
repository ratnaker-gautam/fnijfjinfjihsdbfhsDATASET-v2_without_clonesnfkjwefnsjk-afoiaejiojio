//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define MAX_TOWERS 10
#define MAX_DISKS 10

typedef struct {
    int num_disks;
    int disks[MAX_DISKS];
} Tower;

void print_tower(Tower *tower) {
    for (int i = tower->num_disks - 1; i >= 0; i--) {
        printf("%d ", tower->disks[i]);
    }
    printf("\n");
}

void move_disk(Tower *from, Tower *to) {
    assert(from->num_disks > 0);
    assert(to->num_disks < MAX_DISKS);

    to->disks[to->num_disks++] = from->disks[--from->num_disks];
}

void tower_of_hanoi(int num_disks, Tower *towers) {
    if (num_disks == 1) {
        move_disk(&towers[0], &towers[1]);
        return;
    }

    // Move the top n-1 disks from tower 0 to tower 2
    tower_of_hanoi(num_disks - 1, towers);

    // Move the nth disk from tower 0 to tower 1
    move_disk(&towers[0], &towers[1]);

    // Move the n-1 disks from tower 2 to tower 1
    tower_of_hanoi(num_disks - 1, towers);
}

int main() {
    Tower towers[MAX_TOWERS];
    memset(towers, 0, sizeof(towers));

    towers[0].num_disks = 3;
    towers[0].disks[0] = 1;
    towers[0].disks[1] = 2;
    towers[0].disks[2] = 3;

    tower_of_hanoi(3, towers);

    for (int i = 0; i < MAX_TOWERS; i++) {
        print_tower(&towers[i]);
    }

    return 0;
}