//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main() {
    // Set up the Tower of Hanoi problem
    int num_disks = 5;
    char source_rod[num_disks];
    char destination_rod[num_disks];
    char auxiliary_rod[num_disks];
    strcpy(source_rod, "H");
    strcpy(destination_rod, "M");
    strcpy(auxiliary_rod, "N");

    // Print the initial state of the Tower of Hanoi
    printf("Initial state of the Tower of Hanoi:\n");
    printf("Disk 1: %c\n", source_rod[0]);
    printf("Disk 2: %c\n", source_rod[1]);
    printf("Disk 3: %c\n", source_rod[2]);
    printf("Disk 4: %c\n", source_rod[3]);
    printf("Disk 5: %c\n", source_rod[4]);

    // Print the move from source to auxiliary rod
    printf("\nMoving disk 1 to auxiliary rod:\n");
    printf("Disk 1: %c\n", source_rod[0]);
    printf("Disk 2: %c\n", source_rod[1]);
    printf("Disk 3: %c\n", source_rod[2]);
    printf("Disk 4: %c\n", source_rod[3]);
    printf("Disk 5: %c\n", source_rod[4]);

    // Print the move from source to destination rod
    printf("\nMoving disk 1 to destination rod:\n");
    printf("Disk 1: %c\n", source_rod[0]);
    printf("Disk 2: %c\n", source_rod[1]);
    printf("Disk 3: %c\n", source_rod[2]);
    printf("Disk 4: %c\n", source_rod[3]);
    printf("Disk 5: %c\n", source_rod[4]);

    // Print the move from auxiliary rod to destination rod
    printf("\nMoving disk 1 to destination rod:\n");
    printf("Disk 1: %c\n", source_rod[0]);
    printf("Disk 2: %c\n", source_rod[1]);
    printf("Disk 3: %c\n", source_rod[2]);
    printf("Disk 4: %c\n", source_rod[3]);
    printf("Disk 5: %c\n", source_rod[4]);

    // Print the final state of the Tower of Hanoi
    printf("\nFinal state of the Tower of Hanoi:\n");
    printf("Disk 1: %c\n", destination_rod[0]);
    printf("Disk 2: %c\n", destination_rod[1]);
    printf("Disk 3: %c\n", destination_rod[2]);
    printf("Disk 4: %c\n", destination_rod[3]);
    printf("Disk 5: %c\n", destination_rod[4]);

    return 0;
}