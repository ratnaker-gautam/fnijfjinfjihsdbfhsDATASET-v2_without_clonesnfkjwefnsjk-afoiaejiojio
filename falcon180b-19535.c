//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

// Recursive function to print the tower of Hanoi
void towerOfHanoi(int n, char from_rod, char to_rod, char aux_rod)
{
    // Base case
    if (n == 1)
    {
        printf("Move disk 1 from rod %c to rod %c\n", from_rod, to_rod);
        return;
    }

    // Recursive case
    towerOfHanoi(n - 1, from_rod, aux_rod, to_rod);
    printf("Move disk %d from rod %c to rod %c\n", n, from_rod, to_rod);
    towerOfHanoi(n - 1, aux_rod, to_rod, from_rod);
}

// Function to generate a random number between 1 and n
int randInt(int n)
{
    return rand() % n + 1;
}

int main()
{
    int n;

    // Get a random number of disks
    srand(time(NULL));
    n = randInt(MAX);

    // Print the initial state of the tower
    printf("Initial state of the tower:\n");
    for (int i = n; i >= 1; i--)
        printf("Disk %d is on rod A\n", i);

    // Move the tower to rod B
    printf("\nMoving the tower from rod A to rod B:\n");
    towerOfHanoi(n, 'A', 'B', 'C');

    // Move the tower to rod C
    printf("\nMoving the tower from rod B to rod C:\n");
    towerOfHanoi(n, 'B', 'C', 'A');

    return 0;
}