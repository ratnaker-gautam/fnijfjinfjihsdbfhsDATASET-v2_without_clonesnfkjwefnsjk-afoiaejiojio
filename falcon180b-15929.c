//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DISKS 100
#define MIN_MOVES (2*MAX_DISKS-1)
#define MAX_MOVES (3*MAX_DISKS-1)

struct tower {
    int num_disks;
    char name[20];
};

void display_tower(struct tower t) {
    printf("Tower %s has %d disks.\n", t.name, t.num_disks);
}

void move_disk(struct tower from, struct tower to, int num_disks) {
    printf("Moving disk %d from %s to %s...\n", num_disks, from.name, to.name);
}

int main() {
    srand(time(NULL));

    struct tower towers[3];
    for (int i = 0; i < 3; i++) {
        towers[i].num_disks = rand() % MAX_DISKS + 1;
        sprintf(towers[i].name, "Tower %d", i+1);
    }

    int num_moves = rand() % (MAX_MOVES - MIN_MOVES) + MIN_MOVES;
    printf("Solving Tower of Hanoi with %d disks in %d moves...\n", towers[0].num_disks, num_moves);

    int moves_left = num_moves;
    int current_tower = 0;
    while (towers[0].num_disks > 0 && moves_left > 0) {
        int next_tower = (current_tower + 1) % 3;
        if (towers[next_tower].num_disks == 0 || towers[next_tower].num_disks >= towers[0].num_disks) {
            current_tower = (current_tower + 2) % 3;
        } else {
            int disk_to_move = towers[0].num_disks - 1;
            move_disk(towers[0], towers[next_tower], disk_to_move);
            towers[0].num_disks--;
            towers[next_tower].num_disks++;
            moves_left--;
        }
    }

    printf("Tower of Hanoi solved in %d moves.\n", num_moves - moves_left);

    return 0;
}