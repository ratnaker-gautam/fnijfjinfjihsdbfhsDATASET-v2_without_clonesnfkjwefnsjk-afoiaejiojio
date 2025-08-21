//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define NUM_DISKS 5
#define NUM_SPIRES 3

typedef struct {
    int size;
    char* name;
} Disk;

typedef struct {
    Disk* disks[NUM_DISKS];
    int top;
} Spire;

void initialize_spire(Spire* spire, int num_disks) {
    for (int i = 0; i < num_disks; i++) {
        spire->disks[i] = malloc(sizeof(Disk));
        spire->disks[i]->size = num_disks - i;
        spire->disks[i]->name = malloc(10);
        sprintf(spire->disks[i]->name, "Disk %d", num_disks - i);
    }
    spire->top = num_disks - 1;
}

void print_spire(Spire* spire) {
    for (int i = spire->top; i >= 0; i--) {
        printf("%s\n", spire->disks[i]->name);
    }
    printf("-----------------\n");
}

void move_disk(Spire* from, Spire* to) {
    Disk* disk = from->disks[from->top--];
    to->disks[++to->top] = disk;
}

int solve_tower(Spire* spires, int num_disks, int from, int to, int via) {
    if (num_disks == 1) {
        move_disk(spires + from, spires + to);
        return 1;
    } else {
        int moves = solve_tower(spires, num_disks - 1, from, via, to);
        moves += solve_tower(spires, 1, from, to, via);
        moves += solve_tower(spires, num_disks - 1, via, to, from);
        return moves;
    }
}

int main() {
    Spire spires[NUM_SPIRES];

    for (int i = 0; i < NUM_SPIRES; i++) {
        initialize_spire(spires + i, NUM_DISKS);
    }

    int moves = solve_tower(spires, NUM_DISKS, 0, 2, 1);
    printf("Number of moves required: %d\n", moves);

    for (int i = 0; i < NUM_SPIRES; i++) {
        print_spire(spires + i);
    }

    for (int i = 0; i < NUM_SPIRES; i++) {
        for (int j = 0; j < NUM_DISKS; j++) {
            free(spires[i].disks[j]->name);
            free(spires[i].disks[j]);
        }
    }

    return 0;
}