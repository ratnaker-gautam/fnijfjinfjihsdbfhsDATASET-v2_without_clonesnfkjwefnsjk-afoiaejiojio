//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define DISK_COUNT 6
#define SOURCE_TOWER 'A'
#define DEST_TOWER 'C'
#define AUX_TOWER 'B'

typedef struct {
    char tower;
    int disks;
} tower_t;

void init_towers(tower_t *tower_arr) {
    int i;

    for (i = 0; i < DISK_COUNT; i++) {
        tower_arr[i].tower = ' ';
        tower_arr[i].disks = i + 1;
    }
}

void print_towers(tower_t *tower_arr) {
    int i;

    printf("Current state of towers:\n");
    for (i = 0; i < DISK_COUNT; i++) {
        printf("Tower %c: %d\n", tower_arr[i].tower, tower_arr[i].disks);
    }
}

void hanoi(tower_t *source, tower_t *aux, tower_t *dest, int disks) {
    if (disks > 0) {
        hanoi(source, dest, aux, disks - 1);

        // Move the top disk from source to destination
        if (source->disks > 0) {
            source->tower = ' ';
            dest->tower = source->disks;
            dest->disks++;

            printf("Move disk %d from tower %c to tower %c\n", source->disks, source->tower, dest->tower);
            fflush(stdout);
            usleep(1000000);
        }

        hanoi(aux, dest, source, disks - 1);
    }
}

int main() {
    tower_t towers_arr[DISK_COUNT];

    srand(time(NULL));

    init_towers(towers_arr);
    towers_arr[SOURCE_TOWER - 'A'].tower = 'A';
    towers_arr[DEST_TOWER - 'A'].tower = 'C';
    towers_arr[AUX_TOWER - 'A'].tower = 'B';

    printf("Let's play an enchanted Tower of Hanoi game!\n");
    printf("In this game, %d disks will be moved from tower %c to tower %c using tower %c as an auxiliary tower.\n", DISK_COUNT, SOURCE_TOWER, DEST_TOWER, AUX_TOWER);

    print_towers(towers_arr);

    hanoi(&towers_arr[SOURCE_TOWER - 'A'], &towers_arr[AUX_TOWER - 'A'], &towers_arr[DEST_TOWER - 'A'], DISK_COUNT);

    print_towers(towers_arr);

    printf("The magical journey is complete! All disks have been moved to tower %c.\n", DEST_TOWER);

    return 0;
}