//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_RODS 3
#define MAX_DISKS 10
#define DISK_NAME_LENGTH 10

typedef struct {
    char name[DISK_NAME_LENGTH];
    int position;
} Rod;

void hanoi(int num_disks, Rod rods[], int source, int target, int auxiliary);
void print_rods(Rod rods[]);
void move_disk(Rod *source, Rod *target);

int main() {
    Rod rods[NUM_RODS] = {{"Campfire", 0}, {"Tent", 1}, {"Firewood", 2}};
    int num_disks = 3;

    printf("Camping Tower of Hanoi Problem\n");
    printf("------------------------------\n");
    hanoi(num_disks, rods, 0, 2, 1);
    print_rods(rods);

    return 0;
}

void hanoi(int num_disks, Rod rods[], int source, int target, int auxiliary) {
    if (num_disks > 0) {
        hanoi(num_disks - 1, rods, source, auxiliary, target);
        move_disk(&rods[source], &rods[target]);
        hanoi(num_disks - 1, rods, auxiliary, target, source);
    }
}

void print_rods(Rod rods[]) {
    for (int i = 0; i < NUM_RODS; ++i) {
        printf("%s: ", rods[i].name);
        if (rods[i].position > 0) {
            printf("Disk %d\n", rods[i].position);
        } else {
            printf("Empty\n");
        }
    }
}

void move_disk(Rod *source, Rod *target) {
    if (source->position > 0 && target->position == 0) {
        target->position = source->position;
        source->position = 0;
        printf("Moved disk %d from %s to %s\n", source->position, source->name, target->name);
    }
}