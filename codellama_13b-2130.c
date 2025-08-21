//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: authentic
/*
 * Tower of Hanoi
 *
 * A classic puzzle with three rods and n disks.
 * The goal is to move all disks from the first rod to the third rod using the second rod as a temporary storage.
 *
 * Written in C by [Your Name]
 */

#include <stdio.h>

// Number of disks
#define N 5

// Structure to represent a disk
typedef struct {
    int size;
    char *color;
} disk_t;

// Structure to represent a rod
typedef struct {
    disk_t *disks[N];
    int num_disks;
} rod_t;

// Function to move a disk from one rod to another
void move_disk(rod_t *from, rod_t *to, rod_t *temp) {
    // Check if the rod has any disks
    if (from->num_disks == 0) {
        printf("Error: Cannot move disk from empty rod\n");
        return;
    }

    // Check if the destination rod has a larger disk
    if (to->num_disks > 0 && from->disks[from->num_disks - 1]->size > to->disks[to->num_disks - 1]->size) {
        printf("Error: Cannot move larger disk on top of smaller disk\n");
        return;
    }

    // Move the disk from the source rod to the destination rod
    to->disks[to->num_disks++] = from->disks[from->num_disks - 1];
    from->num_disks--;
}

// Function to solve the Tower of Hanoi problem
void hanoi(int num_disks, rod_t *source, rod_t *destination, rod_t *temp) {
    if (num_disks == 1) {
        move_disk(source, destination, temp);
    } else {
        hanoi(num_disks - 1, source, temp, destination);
        move_disk(source, destination, temp);
        hanoi(num_disks - 1, temp, destination, source);
    }
}

int main() {
    // Initialize the rods
    rod_t rod1 = {.num_disks = 0};
    rod_t rod2 = {.num_disks = 0};
    rod_t rod3 = {.num_disks = 0};

    // Initialize the disks
    disk_t disk1 = {.size = 1, .color = "red"};
    disk_t disk2 = {.size = 2, .color = "green"};
    disk_t disk3 = {.size = 3, .color = "blue"};
    disk_t disk4 = {.size = 4, .color = "yellow"};
    disk_t disk5 = {.size = 5, .color = "orange"};

    // Add the disks to the rods
    rod1.disks[rod1.num_disks++] = &disk1;
    rod1.disks[rod1.num_disks++] = &disk2;
    rod1.disks[rod1.num_disks++] = &disk3;
    rod1.disks[rod1.num_disks++] = &disk4;
    rod1.disks[rod1.num_disks++] = &disk5;

    // Solve the Tower of Hanoi problem
    hanoi(N, &rod1, &rod3, &rod2);

    return 0;
}