//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100
#define TOWER_A 0
#define TOWER_B 1
#define TOWER_C 2

int main() {
    int num_disks, tower_from, tower_to, tower_aux;
    int *tower;
    time_t start_time, end_time;
    double elapsed_time;

    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    tower = (int *) malloc(num_disks * sizeof(int));
    if (tower == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("Initializing towers...\n");
    for (int i = 0; i < num_disks; i++) {
        tower[i] = i;
    }

    printf("Enter the tower to move disks from: ");
    scanf("%d", &tower_from);
    printf("Enter the tower to move disks to: ");
    scanf("%d", &tower_to);
    printf("Enter the auxiliary tower: ");
    scanf("%d", &tower_aux);

    start_time = time(NULL);
    printf("Moving disks from tower %d to tower %d using tower %d as auxiliary...\n", tower_from, tower_to, tower_aux);
    move_disks(num_disks, tower_from, tower_to, tower_aux);
    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);
    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    return 0;
}

void move_disks(int num_disks, int tower_from, int tower_to, int tower_aux) {
    if (num_disks == 1) {
        printf("Moving disk 1 from tower %d to tower %d...\n", tower_from, tower_to);
        printf("Disk 1 moved successfully!\n");
    } else {
        move_disks(num_disks - 1, tower_from, tower_aux, tower_to);
        printf("Moving disk %d from tower %d to tower %d...\n", num_disks, tower_from, tower_to);
        printf("Disk %d moved successfully!\n", num_disks);
        move_disks(num_disks - 1, tower_aux, tower_to, tower_from);
    }
}