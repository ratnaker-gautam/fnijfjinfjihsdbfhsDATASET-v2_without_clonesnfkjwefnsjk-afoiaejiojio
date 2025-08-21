//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DISKS 10

// Function to move a disk from source to destination
void moveDisk(int disks, int source, int destination, int aux) {
    if (disks == 1) {
        printf("Move disk 1 from %d to %d\n", source, destination);
    } else {
        moveDisk(disks - 1, source, aux, destination);
        printf("Move disk %d from %d to %d\n", disks, source, destination);
        moveDisk(disks - 1, aux, destination, source);
    }
}

// Function to check if a move is valid
int isValidMove(int disks, int source, int destination, int aux) {
    if (source == destination) {
        return 0;
    } else if (source == aux || destination == aux) {
        return 0;
    }
    return 1;
}

// Function to print the current state of the towers
void printTowers(int towers[MAX_DISKS], int n) {
    for (int i = 0; i <= n; i++) {
        printf("%d ", towers[i]);
    }
    printf("\n");
}

int main() {
    int n, source, destination, aux;
    int towers[MAX_DISKS];
    srand(time(NULL));
    n = rand() % MAX_DISKS + 1;
    printf("Number of disks: %d\n", n);
    printf("Initial state:\n");
    for (int i = 0; i <= n; i++) {
        towers[i] = i;
        printf("%d ", towers[i]);
    }
    printf("\n");
    printf("Solving...\n");
    moveDisk(n, 0, 2, 1);
    printf("\n");
    printf("Final state:\n");
    for (int i = 0; i <= n; i++) {
        printf("%d ", towers[i]);
    }
    printf("\n");
    return 0;
}