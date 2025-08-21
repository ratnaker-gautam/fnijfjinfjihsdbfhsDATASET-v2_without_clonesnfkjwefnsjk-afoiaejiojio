//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define DISK_COUNT 10
#define TOWER_COUNT 3

typedef struct {
    int id;
    char name[3];
} Tower;

Tower towers[TOWER_COUNT] = {
    {1, "A"},
    {2, "B"},
    {3, "C"}
};

bool is_valid_move(int source, int target, int disk) {
    return (source != target) && (disk <= towers[source].id);
}

void print_state() {
    int i;
    for (i = 0; i < TOWER_COUNT; i++) {
        printf("%s: ", towers[i].name);
        printf("%d\n", towers[i].id);
    }
}

void move_disk(int source, int target) {
    if (is_valid_move(source, target, towers[source].id)) {
        towers[target].id += towers[source].id;
        towers[source].id = 0;
        printf("Move disk %d from %s to %s.\n", towers[source].id, towers[source].name, towers[target].name);
    } else {
        printf("Invalid move. Disk %d cannot be moved from %s to %s.\n", towers[source].id, towers[source].name, towers[target].name);
    }
}

void hanoi(int disks, int source, int target, int auxiliary) {
    if (disks > 0) {
        hanoi(disks - 1, source, auxiliary, target);
        move_disk(source, target);
        hanoi(disks - 1, auxiliary, target, source);
    }
}

int main() {
    srand(time(NULL));

    towers[0].id = DISK_COUNT;

    if (DISK_COUNT % 2 == 0) {
        towers[1].id = rand() % DISK_COUNT + 1;
        towers[2].id = DISK_COUNT - towers[1].id;
    } else {
        towers[1].id = rand() % (DISK_COUNT / 2 + 1) + 1;
        towers[2].id = towers[1].id;
        towers[0].id -= towers[1].id;
    }

    printf("Initial state:\n");
    print_state();

    hanoi(DISK_COUNT, 1, 3, 2);

    printf("Final state:\n");
    print_state();

    return 0;
}