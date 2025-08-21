//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOWERS 3
#define MAX_DISKS 8

typedef struct {
    int num_disks;
    int disks[MAX_DISKS];
} tower;

void print_towers(tower towers[MAX_TOWERS]) {
    for (int i = 0; i < MAX_TOWERS; i++) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j < towers[i].num_disks; j++) {
            printf("%d ", towers[i].disks[j]);
        }
        printf("\n");
    }
}

void move_disk(tower *from, tower *to) {
    if (from->num_disks == 0) {
        return;
    }

    int disk = from->disks[from->num_disks - 1];
    from->num_disks--;
    to->disks[to->num_disks++] = disk;
}

void towers_of_hanoi(tower towers[MAX_TOWERS], int num_disks) {
    if (num_disks <= 0 || num_disks > MAX_DISKS) {
        return;
    }

    // Initialize the towers.
    for (int i = 0; i < MAX_TOWERS; i++) {
        towers[i].num_disks = 0;
    }

    // Put all the disks on the first tower.
    for (int i = num_disks; i > 0; i--) {
        towers[0].disks[towers[0].num_disks++] = i;
    }

    // Print the initial state of the towers.
    print_towers(towers);

    // Solve the puzzle.
    towers_of_hanoi_helper(towers, num_disks, 0, 1, 2);
}

void towers_of_hanoi_helper(tower towers[MAX_TOWERS], int num_disks, int from, int to, int aux) {
    if (num_disks == 1) {
        move_disk(&towers[from], &towers[to]);
        return;
    }

    // Move the top num_disks - 1 disks from the `from` tower to the `aux` tower.
    towers_of_hanoi_helper(towers, num_disks - 1, from, aux, to);

    // Move the remaining disk from the `from` tower to the `to` tower.
    move_disk(&towers[from], &towers[to]);

    // Move the num_disks - 1 disks from the `aux` tower to the `to` tower.
    towers_of_hanoi_helper(towers, num_disks - 1, aux, to, from);
}

int main() {
    tower towers[MAX_TOWERS];
    int num_disks;

    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    towers_of_hanoi(towers, num_disks);

    return 0;
}