//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: innovative
#include <stdio.h>

int main() {
    // Define the initial state of the problem
    int num_disks = 3;
    int source = 1;
    int destination = 2;
    int aux = 3;

    // Print the initial state of the problem
    printf("Initial state:\n");
    printf("Source: %d\n", source);
    printf("Destination: %d\n", destination);
    printf("Auxiliary: %d\n", aux);

    // Define the recursive function that solves the problem
    void move_disks(int n, int source, int destination, int aux) {
        if (n == 1) {
            // Move the disk from the source to the destination
            printf("Move disk %d from source %d to destination %d\n",
                   n, source, destination);
            return;
        }

        // Move the disk from the source to the auxiliary
        move_disks(n-1, source, aux, destination);

        // Move the disk from the source to the destination
        printf("Move disk %d from source %d to destination %d\n",
               n, source, destination);

        // Move the disk from the auxiliary to the destination
        move_disks(n-1, aux, destination, source);
    }

    // Call the recursive function to solve the problem
    move_disks(num_disks, source, destination, aux);

    // Print the final state of the problem
    printf("Final state:\n");
    printf("Source: %d\n", source);
    printf("Destination: %d\n", destination);
    printf("Auxiliary: %d\n", aux);

    // Print a message indicating the successful completion of the program
    printf("Tower of Hanoi problem solved!\n");

    // Return 0 to indicate successful completion of the program
    return 0;
}