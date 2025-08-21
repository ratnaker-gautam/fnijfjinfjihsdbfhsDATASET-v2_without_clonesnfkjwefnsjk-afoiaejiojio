//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define DELAY 100000

int main()
{
    int n, i;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_DISKS)
    {
        printf("Invalid number of disks.\n");
        return 0;
    }

    int from_rod = 0;
    int to_rod = 2;
    int aux_rod = 1;

    // Randomize the initial position of the disks
    srand(time(NULL));
    for (i = n; i >= 1; i--)
    {
        int random_rod = rand() % 3;
        if (random_rod == 0)
        {
            from_rod = 0;
            to_rod = 2;
            aux_rod = 1;
        }
        else if (random_rod == 1)
        {
            from_rod = 1;
            to_rod = 0;
            aux_rod = 2;
        }
        else
        {
            from_rod = 2;
            to_rod = 0;
            aux_rod = 1;
        }
        printf("Disk %d is initially on rod %d.\n", i, random_rod);
    }

    // Solve the Tower of Hanoi problem
    hanoi(n, from_rod, to_rod, aux_rod);

    return 0;
}

void hanoi(int n, int from_rod, int to_rod, int aux_rod)
{
    if (n == 1)
    {
        printf("Move disk 1 from rod %d to rod %d.\n", from_rod, to_rod);
        return;
    }

    hanoi(n - 1, from_rod, aux_rod, to_rod);

    printf("Move disk %d from rod %d to rod %d.\n", n, from_rod, to_rod);

    hanoi(n - 1, aux_rod, to_rod, from_rod);
}