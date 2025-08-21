//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DISKS 100

int main(void) {
    int num_disks, start_rod, end_rod, temp_rod;
    clock_t start_time, end_time;
    double cpu_time_used;

    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    int* rods = (int*)malloc(3 * sizeof(int));
    rods[0] = 0;
    rods[1] = 1;
    rods[2] = 2;

    printf("Starting configuration:\n");
    for (int i = 0; i < num_disks; i++) {
        printf("%d ", rods[i] + 1);
    }
    printf("\n");

    start_rod = 0;
    end_rod = 2;

    start_time = clock();
    move_tower(start_rod, end_rod, num_disks, rods);
    end_time = clock();

    cpu_time_used = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Time taken to solve the problem: %lf seconds\n", cpu_time_used);

    free(rods);

    return 0;
}

void move_tower(int start_rod, int end_rod, int num_disks, int* rods) {
    if (num_disks == 1) {
        printf("Move disk 1 from rod %d to rod %d\n", start_rod, end_rod);
        rods[start_rod] = 0;
        rods[end_rod] = 1;
    } else {
        int temp_rod = 3 - start_rod - end_rod;

        move_tower(start_rod, temp_rod, num_disks - 1, rods);

        printf("Move disk %d from rod %d to rod %d\n", num_disks, start_rod, end_rod);
        rods[start_rod] = 0;
        rods[end_rod] = 1;

        move_tower(temp_rod, end_rod, num_disks - 1, rods);
    }
}