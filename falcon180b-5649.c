//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100

int main(int argc, char *argv[]) {
    int n = 0;
    int *tower = NULL;
    int source = 0, target = 1, temp = 2;
    char choice;

    if (argc > 1) {
        n = atoi(argv[1]);
    } else {
        printf("Enter the number of disks: ");
        scanf("%d", &n);
    }

    tower = (int *)malloc(MAX_DISKS * sizeof(int));

    printf("Tower of Hanoi: %d disks\n", n);
    printf("Press 'a' to start animation or any other key to print steps.\n");
    scanf(" %c", &choice);

    if (choice == 'a') {
        struct timespec start, end;
        unsigned int seed = time(NULL);
        srand(seed);
        for (int i = 0; i < n; i++) {
            tower[i] = rand() % 100;
        }
        printf("Initial tower:\n");
        print_tower(tower, n);
        clock_gettime(CLOCK_REALTIME, &start);
        for (int i = n; i > 0; i--) {
            move_disk(tower, i, source, target, temp);
            printf("Step %d:\n", i);
            print_tower(tower, n);
            usleep(100000);
        }
        clock_gettime(CLOCK_REALTIME, &end);
        double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000;
        printf("Elapsed time: %.2f seconds\n", elapsed);
    } else {
        printf("Initial tower:\n");
        for (int i = n; i >= 1; i--) {
            tower[n - i] = i;
        }
        printf("Target tower:\n");
        for (int i = 0; i < n; i++) {
            printf("%d ", tower[i]);
        }
        printf("\n");

        for (int i = n; i >= 1; i--) {
            printf("Step %d:\n", i);
            print_tower(tower, n);
            move_disk(tower, i, source, target, temp);
        }
    }

    free(tower);
    return 0;
}

void move_disk(int *tower, int n, int source, int target, int temp) {
    if (n == 1) {
        printf("Move disk 1 from %d to %d\n", source, target);
        tower[source] = 0;
        tower[target] = 1;
    } else {
        move_disk(tower, n - 1, source, temp, target);
        printf("Move disk %d from %d to %d\n", n, source, target);
        tower[source] = 0;
        tower[target] = n;
    }
}

void print_tower(int *tower, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", tower[i]);
    }
    printf("\n");
}