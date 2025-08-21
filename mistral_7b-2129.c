//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    int num_disks;
    char name[20];
} pole_t;

typedef struct {
    int num_disks;
    int current_disk;
    pole_t *from, *to, *aux;
} move_t;

void print_pole(pole_t pole) {
    printf("%s: ", pole.name);
    for (int i = pole.num_disks; i > 0; i--) {
        printf(" Disk %d", i);
    }
    printf("\n");
}

void hanoi(int num_disks, pole_t *from, pole_t *to, pole_t *aux) {
    if (num_disks == 0) {
        return;
    }

    move_t move;
    move.num_disks = num_disks;
    move.current_disk = num_disks;
    move.from = from;
    move.to = to;
    move.aux = aux;

    printf("\n%s is thinking...\n", move.from->name);

    if (num_disks > 1) {
        hanoi(num_disks - 1, move.aux, move.to, move.from);
    }

    printf("%s: Moving disk %d from %s to %s.\n", move.from->name, move.current_disk, move.from->name, move.to->name);

    print_pole(*move.from);
    print_pole(*move.aux);
    print_pole(*move.to);

    if (num_disks > 1) {
        hanoi(num_disks - 1, move.from, move.aux, move.to);
    }
}

int main() {
    pole_t poles[3] = {{"A", 3}, {"B", 0}, {"C", 0}};

    hanoi(poles[0].num_disks, &poles[0], &poles[1], &poles[2]);

    return 0;
}