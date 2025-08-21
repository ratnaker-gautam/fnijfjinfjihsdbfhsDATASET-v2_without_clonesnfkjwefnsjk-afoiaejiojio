//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to move a disk from one peg to another
void move_disk(int from_peg, int to_peg, int num_disks) {
    if (num_disks > 0) {
        move_disk(from_peg, get_next_peg(from_peg), num_disks - 1);
        printf("Moving disk %d from peg %d to peg %d\n", num_disks, from_peg, to_peg);
        move_disk(get_next_peg(to_peg), from_peg, num_disks);
    }
}

// Function to get the next peg in the Tower of Hanoi
int get_next_peg(int current_peg) {
    if (current_peg == 0) {
        return 1;
    } else if (current_peg == 1) {
        return 2;
    } else {
        return 0;
    }
}

// Function to solve the Tower of Hanoi problem
void solve_hanoi() {
    int num_disks = 4;
    int num_pegs = 3;
    int source_peg = 0;
    int target_peg = 1;
    int auxiliary_peg = 2;
    int num_moves = 0;

    srand(time(NULL)); // Initialize random number generator

    // Generate random starting position for disks
    int disks[num_disks];
    for (int i = 0; i < num_disks; i++) {
        disks[i] = rand() % (num_pegs - 1) + 1; // Random peg number between 1 and num_pegs - 1
    }

    // Move the disks from the source peg to the target peg
    move_disk(source_peg, target_peg, num_disks);
    move_disk(target_peg, auxiliary_peg, num_disks - 1);
    move_disk(auxiliary_peg, source_peg, num_disks - 1);

    // Print the number of moves required
    printf("Number of moves: %d\n", num_moves);
}

int main() {
    solve_hanoi();

    return 0;
}