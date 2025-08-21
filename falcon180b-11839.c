//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_DISKS 10
#define DELAY 100000 // 100ms delay

typedef struct {
    int num_disks;
    int from_rod;
    int to_rod;
    int aux_rod;
} tower_t;

void *move_disk(void *arg) {
    tower_t *tower = (tower_t *) arg;
    int num_disks = tower->num_disks;
    int from_rod = tower->from_rod;
    int to_rod = tower->to_rod;
    int aux_rod = tower->aux_rod;

    if (num_disks == 1) {
        printf("Move disk 1 from rod %d to rod %d\n", from_rod, to_rod);
        sleep(DELAY);
    } else {
        tower_t child_tower;
        child_tower.num_disks = num_disks - 1;
        child_tower.from_rod = from_rod;
        child_tower.to_rod = aux_rod;
        child_tower.aux_rod = to_rod;

        pthread_t child_thread;
        pthread_create(&child_thread, NULL, move_disk, &child_tower);

        printf("Move disk %d from rod %d to rod %d\n", num_disks, from_rod, to_rod);
        sleep(2 * DELAY);

        pthread_join(child_thread, NULL);
    }
}

int main() {
    int num_disks;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    if (num_disks < 1 || num_disks > MAX_DISKS) {
        printf("Invalid number of disks\n");
        return 1;
    }

    printf("Enter the starting rod: ");
    scanf("%d", &num_disks);

    printf("Enter the ending rod: ");
    scanf("%d", &num_disks);

    printf("Enter the auxiliary rod: ");
    scanf("%d", &num_disks);

    tower_t tower;
    tower.num_disks = num_disks;
    tower.from_rod = 1;
    tower.to_rod = 3;
    tower.aux_rod = 2;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, move_disk, &tower);

    pthread_join(thread_id, NULL);

    return 0;
}