//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define MAX_TOWERS 3
#define MAX_DISKS 100

typedef struct {
    int num_disks;
    int disks[MAX_DISKS];
} tower;

void print_tower(tower *t) {
    for (int i = t->num_disks - 1; i >= 0; i--) {
        printf("%d ", t->disks[i]);
    }
    printf("\n");
}

void move_disk(tower *from, tower *to) {
    if (from->num_disks == 0) {
        return;
    }
    int disk = from->disks[from->num_disks - 1];
    from->num_disks--;
    to->disks[to->num_disks++] = disk;
}

int main() {
    srand(time(NULL));

    // Create the towers
    tower towers[MAX_TOWERS];
    for (int i = 0; i < MAX_TOWERS; i++) {
        towers[i].num_disks = 0;
    }

    // Generate a random number of disks
    int num_disks = rand() % MAX_DISKS + 1;

    // Place the disks on the first tower
    for (int i = num_disks - 1; i >= 0; i--) {
        towers[0].disks[towers[0].num_disks++] = i;
    }

    // Solve the puzzle
    int moves = 0;
    while (towers[2].num_disks != num_disks) {
        // Pick a random tower to move from
        int from = rand() % MAX_TOWERS;

        // Pick a random tower to move to
        int to = rand() % MAX_TOWERS;

        // Make sure the move is valid
        if (from == to || (towers[from].num_disks == 0 && towers[to].num_disks > 0)) {
            continue;
        }

        // Move the disk
        move_disk(&towers[from], &towers[to]);

        // Increment the number of moves
        moves++;
    }

    // Print the solution
    printf("Solved in %d moves:\n", moves);
    for (int i = 0; i < MAX_TOWERS; i++) {
        print_tower(&towers[i]);
    }

    return 0;
}