//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM_DISKS 10

typedef struct {
    int num_disks;
    int towers[3];
} Towers;

bool is_valid_move(Towers *towers, int from_tower, int to_tower) {
    if (towers->towers[from_tower] == 0) {
        return false;
    }
    if (towers->towers[to_tower] == 0 || towers->towers[from_tower] < towers->towers[to_tower]) {
        return true;
    }
    return false;
}

void move_disk(Towers *towers, int from_tower, int to_tower) {
    towers->towers[to_tower]++;
    towers->towers[from_tower]--;
}

void print_towers(Towers *towers) {
    for (int i = 0; i < towers->num_disks; i++) {
        printf("%d ", towers->towers[0]);
    }
    printf("\n");
    for (int i = 0; i < towers->num_disks; i++) {
        printf("%d ", towers->towers[1]);
    }
    printf("\n");
    for (int i = 0; i < towers->num_disks; i++) {
        printf("%d ", towers->towers[2]);
    }
    printf("\n");
}

int main() {
    Towers towers;
    towers.num_disks = 3;
    towers.towers[0] = 3;
    towers.towers[1] = 0;
    towers.towers[2] = 0;

    int num_moves = 0;
    while (towers.towers[2] != towers.num_disks) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) {
                    continue;
                }
                if (is_valid_move(&towers, i, j)) {
                    move_disk(&towers, i, j);
                    num_moves++;
                    print_towers(&towers);
                }
            }
        }
    }

    printf("Number of moves: %d\n", num_moves);

    return 0;
}