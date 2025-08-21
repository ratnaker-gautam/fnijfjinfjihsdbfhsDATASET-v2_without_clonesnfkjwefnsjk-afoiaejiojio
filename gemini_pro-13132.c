//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Ken Thompson
#include <stdio.h>

#define NUM_TOWERS 3
#define NUM_RINGS 8

typedef struct {
    int num_rings;
    int rings[NUM_RINGS];
} tower;

void print_towers(tower towers[NUM_TOWERS]) {
    for (int i = 0; i < NUM_TOWERS; i++) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j < towers[i].num_rings; j++) {
            printf("%d ", towers[i].rings[j]);
        }
        printf("\n");
    }
}

void move_ring(tower *from, tower *to) {
    if (from->num_rings == 0) {
        printf("Error: Can't move a ring from an empty tower.\n");
        return;
    }
    if (to->num_rings > 0 && to->rings[to->num_rings - 1] < from->rings[from->num_rings - 1]) {
        printf("Error: Can't move a larger ring onto a smaller ring.\n");
        return;
    }
    to->rings[to->num_rings++] = from->rings[--from->num_rings];
}

void solve_tower_of_hanoi(tower towers[NUM_TOWERS], int n) {
    if (n == 1) {
        move_ring(&towers[0], &towers[1]);
        return;
    }
    solve_tower_of_hanoi(towers, n - 1);
    move_ring(&towers[0], &towers[2]);
    solve_tower_of_hanoi(towers, n - 1);
}

int main() {
    tower towers[NUM_TOWERS] = {
        {0, {}},
        {NUM_RINGS, {1, 2, 3, 4, 5, 6, 7, 8}},
        {0, {}}
    };

    print_towers(towers);
    solve_tower_of_hanoi(towers, NUM_RINGS);
    print_towers(towers);

    return 0;
}