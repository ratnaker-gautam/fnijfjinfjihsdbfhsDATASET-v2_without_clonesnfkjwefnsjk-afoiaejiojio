//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: excited
// A unique C Tower of Hanoi problem example program
#include <stdio.h>
#include <stdlib.h>

// Global variables
int tower1[100], tower2[100], tower3[100];
int num_disks = 10;

// Function to move a disk from one tower to another
void move_disk(int from, int to) {
    // Check if the disk is already in the destination tower
    if (tower3[to] != 0) {
        printf("Cannot move disk %d to tower %d because it is already occupied\n", from, to);
        return;
    }

    // Check if the disk is already in the destination tower
    if (tower1[from] != 0) {
        printf("Cannot move disk %d to tower %d because it is already occupied\n", from, to);
        return;
    }

    // Move the disk
    printf("Moving disk %d from tower %d to tower %d\n", from, from, to);
    tower3[to] = tower1[from];
    tower1[from] = 0;
}

// Function to print the state of the towers
void print_towers() {
    printf("Tower 1: ");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", tower1[i]);
    }
    printf("\n");

    printf("Tower 2: ");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", tower2[i]);
    }
    printf("\n");

    printf("Tower 3: ");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", tower3[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the towers
    for (int i = 0; i < num_disks; i++) {
        tower1[i] = i + 1;
        tower2[i] = 0;
        tower3[i] = 0;
    }

    // Print the initial state of the towers
    print_towers();

    // Move the disks
    for (int i = num_disks - 1; i >= 0; i--) {
        move_disk(i, 0);
    }

    // Print the final state of the towers
    print_towers();

    return 0;
}