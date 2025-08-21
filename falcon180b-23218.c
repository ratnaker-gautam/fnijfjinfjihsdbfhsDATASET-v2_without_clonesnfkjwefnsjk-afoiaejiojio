//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define MAX_MOVES 1000
#define DELAY_MS 10

typedef struct {
    int num_disks;
    int moves;
    int move_time;
    int total_time;
} Tower;

void init_tower(Tower* tower) {
    tower->num_disks = 0;
    tower->moves = 0;
    tower->move_time = 0;
    tower->total_time = 0;
}

void print_tower(Tower* tower) {
    printf("Number of disks: %d\n", tower->num_disks);
    printf("Moves: %d\n", tower->moves);
    printf("Move time: %d ms\n", tower->move_time);
    printf("Total time: %d ms\n", tower->total_time);
}

void move_disk(int num_disks, int from, int to, int* towers, int* tower_index) {
    if (num_disks == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        return;
    }

    move_disk(num_disks - 1, from, to ^ 1, towers, tower_index);
    printf("Move disk %d from %d to %d\n", num_disks, from, to);
    (*tower_index)++;
}

void tower_of_hanoi(int num_disks, Tower* tower) {
    int towers[3] = {0, 1, 2};
    int tower_index = 0;

    init_tower(tower);

    move_disk(num_disks, 0, 2, towers, &tower_index);

    print_tower(tower);
}

int main() {
    srand(time(NULL));

    Tower tower;

    int num_disks = rand() % MAX_DISKS + 1;

    tower_of_hanoi(num_disks, &tower);

    return 0;
}