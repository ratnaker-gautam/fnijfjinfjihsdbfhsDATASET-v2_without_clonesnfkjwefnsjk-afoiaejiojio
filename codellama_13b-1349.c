//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: systematic
#include <stdio.h>

int main() {
    int numDisks = 4;
    int source = 1;
    int destination = 2;
    int auxiliary = 3;
    int numMoves = 0;

    // Print the initial state of the towers
    printf("Initial state:\n");
    printTowers(numDisks, source, destination, auxiliary);

    // Solve the Tower of Hanoi problem
    solveTowers(numDisks, source, destination, auxiliary, &numMoves);

    // Print the final state of the towers
    printf("\nFinal state:\n");
    printTowers(numDisks, source, destination, auxiliary);

    // Print the number of moves required
    printf("\nNumber of moves: %d\n", numMoves);

    return 0;
}

void solveTowers(int numDisks, int source, int destination, int auxiliary, int* numMoves) {
    if (numDisks == 1) {
        // Move the top disk from the source tower to the destination tower
        moveDisk(source, destination, numMoves);
    } else {
        // Move the top numDisks-1 disks from the source tower to the auxiliary tower
        solveTowers(numDisks-1, source, auxiliary, destination, numMoves);

        // Move the top disk from the source tower to the destination tower
        moveDisk(source, destination, numMoves);

        // Move the top numDisks-1 disks from the auxiliary tower to the destination tower
        solveTowers(numDisks-1, auxiliary, destination, source, numMoves);
    }
}

void moveDisk(int source, int destination, int* numMoves) {
    // Print the move
    printf("Move disk from %d to %d\n", source, destination);

    // Update the number of moves
    (*numMoves)++;
}

void printTowers(int numDisks, int source, int destination, int auxiliary) {
    // Print the towers
    printf("Tower %d: ", source);
    printDisks(numDisks, source);
    printf("Tower %d: ", destination);
    printDisks(numDisks, destination);
    printf("Tower %d: ", auxiliary);
    printDisks(numDisks, auxiliary);
}

void printDisks(int numDisks, int tower) {
    // Print the disks in the tower
    for (int i = 1; i <= numDisks; i++) {
        printf("Disk %d ", i);
    }
}