//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define NUM_TOWERS 3
#define NUM_DISKS 5

typedef struct {
    int num_disks;
    int disks[NUM_DISKS];
} tower;

void print_towers(tower towers[NUM_TOWERS]) {
    for (int i = 0; i < NUM_TOWERS; i++) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j < towers[i].num_disks; j++) {
            printf("%d ", towers[i].disks[j]);
        }
        printf("\n");
    }
}

void move_disk(tower *from, tower *to) {
    int disk = from->disks[from->num_disks - 1];
    from->num_disks--;
    to->disks[to->num_disks++] = disk;
}

void solve_tower_of_hanoi(tower towers[NUM_TOWERS], int num_disks, int from, int to, int via) {
    if (num_disks == 1) {
        move_disk(&towers[from], &towers[to]);
    } else {
        solve_tower_of_hanoi(towers, num_disks - 1, from, via, to);
        move_disk(&towers[from], &towers[to]);
        solve_tower_of_hanoi(towers, num_disks - 1, via, to, from);
    }
}

int main() {
    tower towers[NUM_TOWERS];
    for (int i = 0; i < NUM_TOWERS; i++) {
        towers[i].num_disks = 0;
    }

    for (int i = NUM_DISKS - 1; i >= 0; i--) {
        towers[0].disks[towers[0].num_disks++] = i;
    }

    print_towers(towers);

    solve_tower_of_hanoi(towers, NUM_DISKS, 0, 2, 1);

    print_towers(towers);

    return 0;
}