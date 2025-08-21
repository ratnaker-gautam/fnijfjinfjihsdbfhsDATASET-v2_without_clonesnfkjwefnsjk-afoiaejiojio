//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define DISK_COUNT 4
#define TOWER_NAME_LENGTH 10

typedef struct {
    char name[TOWER_NAME_LENGTH];
    int height;
} Tower;

void print_towers(Tower towers[DISK_COUNT]);
void hanoi(int disks, char from_rod, char to_rod, char aux_rod);
int main() {
    srand(time(NULL));

    Tower towers[DISK_COUNT];

    strcpy(towers[0].name, "Neo's Tower");
    strcpy(towers[1].name, "Oracle's Tower");
    strcpy(towers[2].name, "Morpheus' Tower");
    strcpy(towers[3].name, "Sphinx's Tower");

    for (int i = DISK_COUNT - 1; i >= 0; --i) {
        towers[i].height = rand() % 3 + 1;
        printf("Initial %s height: %d\n", towers[i].name, towers[i].height);
    }

    hanoi(DISK_COUNT, 'N', 'O', 'M');

    print_towers(towers);

    return 0;
}

void hanoi(int disks, char from_rod, char to_rod, char aux_rod) {
    if (disks > 0) {
        hanoi(disks - 1, from_rod, aux_rod, to_rod);
        printf("Move disk %d from %s to %s\n", disks, from_rod, to_rod);
        usleep(100000 * disks);
        hanoi(disks - 1, aux_rod, to_rod, from_rod);
    }
}

void print_towers(Tower towers[DISK_COUNT]) {
    printf("\nCurrent state:\n");
    for (int i = 0; i < DISK_COUNT; ++i) {
        printf("%s: height: %d\n", towers[i].name, towers[i].height);
    }
}