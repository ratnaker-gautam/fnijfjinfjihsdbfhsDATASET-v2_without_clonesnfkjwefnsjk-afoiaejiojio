//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_TOWERS 3
#define MAX_DISKS 10

typedef struct {
    uint32_t num_disks;
    uint32_t disks[MAX_DISKS];
} tower_t;

void print_towers(tower_t towers[MAX_TOWERS]) {
    for (uint32_t i = 0; i < MAX_TOWERS; i++) {
        printf("Tower %u: ", i + 1);
        for (uint32_t j = 0; j < towers[i].num_disks; j++) {
            printf("%u ", towers[i].disks[j]);
        }
        printf("\n");
    }
}

void move_disk(tower_t *from, tower_t *to) {
    if (from->num_disks == 0) {
        return;
    }

    uint32_t disk = from->disks[from->num_disks - 1];
    from->num_disks--;
    to->disks[to->num_disks] = disk;
    to->num_disks++;
}

void hanoi(tower_t towers[MAX_TOWERS], uint32_t n, uint32_t from, uint32_t to, uint32_t aux) {
    if (n == 1) {
        move_disk(&towers[from], &towers[to]);
        return;
    }

    hanoi(towers, n - 1, from, aux, to);
    move_disk(&towers[from], &towers[to]);
    hanoi(towers, n - 1, aux, to, from);
}

int main() {
    tower_t towers[MAX_TOWERS] = {
        {
            .num_disks = 3,
            .disks = {3, 2, 1},
        },
        {
            .num_disks = 0,
        },
        {
            .num_disks = 0,
        },
    };

    printf("Initial state:\n");
    print_towers(towers);

    hanoi(towers, 3, 0, 1, 2);

    printf("\nFinal state:\n");
    print_towers(towers);

    return 0;
}