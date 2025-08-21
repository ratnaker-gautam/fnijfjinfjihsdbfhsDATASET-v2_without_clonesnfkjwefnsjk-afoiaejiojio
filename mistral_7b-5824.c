//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define DISK_COUNT 10
#define SOURCE_TOWER 'A'
#define DEST_TOWER 'C'
#define AUX_TOWER 'B'

typedef struct {
    int id;
    char tower;
} Disk;

Disk towers[DISK_COUNT];

void print_towers() {
    printf("\nCurrent state of towers:\n");
    for (int i = 1; i <= DISK_COUNT; i++) {
        printf("Tower %c: Disk %d\n", towers[i - 1].tower, towers[i - 1].id);
    }
}

void hanoi(int numDisks, char source, char aux, char dest) {
    if (numDisks == 1) {
        towers[DISK_COUNT - towers[numDisks - 1].id - 1].tower = dest;
        print_towers();
        usleep(100000);
        towers[DISK_COUNT - towers[numDisks - 1].id - 1].id = -1;
        return;
    }

    hanoi(numDisks - 1, source, dest, aux);
    towers[DISK_COUNT - towers[numDisks - 1].id - 1].tower = dest;
    towers[DISK_COUNT - towers[numDisks - 1].id - 1].id = -1;
    print_towers();

    usleep(100000);

    towers[0].id = numDisks;

    hanoi(numDisks - 1, aux, source, dest);
}

int main() {
    int seed = time(NULL);
    srand(seed);

    for (int i = 0; i < DISK_COUNT; i++) {
        towers[i].id = i + 1;
        towers[i].tower = SOURCE_TOWER;
    }

    hanoi(DISK_COUNT, SOURCE_TOWER, AUX_TOWER, DEST_TOWER);

    return 0;
}