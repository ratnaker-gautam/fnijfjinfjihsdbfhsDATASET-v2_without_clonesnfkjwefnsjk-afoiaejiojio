//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define DELAY 100000 // 100ms

// Function to print the disks
void print_disks(int n, char from, char to, char aux) {
    int i;
    for (i = 0; i < n; i++) {
        printf("Disk %d is on peg %c.\n", i + 1, from + i);
    }
    printf("Move disk %d from peg %c to peg %c.\n", n, from, to);
    for (i = 0; i < n - 1; i++) {
        printf("Disk %d is on peg %c.\n", i + 1, from + i);
    }
    printf("Disk %d is on peg %c.\n", n, to);
}

// Function to check if the move is valid
int is_valid_move(int n, char from, char to, char aux) {
    if (from == to) {
        return 0; // Cannot move disk to the same peg
    }
    if (from == 'A' && to == 'C' && aux == 'B') {
        return 0; // Cannot move disk from A to C directly
    }
    if (to == 'A' && from == 'C' && aux == 'B') {
        return 0; // Cannot move disk from C to A directly
    }
    return 1; // Move is valid
}

// Function to move the disks
void move_disks(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Move disk 1 from peg %c to peg %c.\n", from, to);
        return;
    }
    move_disks(n - 1, from, aux, to); // Move n-1 disks from from to aux
    printf("Move disk %d from peg %c to peg %c.\n", n, from, to);
    move_disks(n - 1, aux, to, from); // Move n-1 disks from aux to to
}

// Function to solve the Tower of Hanoi problem
void tower_of_hanoi(int n) {
    char from = 'A', to = 'C', aux = 'B';
    int i;
    for (i = n; i >= 1; i--) {
        print_disks(i, from, to, aux);
        if (is_valid_move(i, from, to, aux)) {
            move_disks(i, from, to, aux);
        }
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_DISKS + 1;
    printf("Solving the Tower of Hanoi problem with %d disks...\n", n);
    tower_of_hanoi(n);
    return 0;
}