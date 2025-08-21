//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SECTOR_SIZE 100
#define NUM_SECTORS 10000

typedef struct {
    int x;
    int y;
    int z;
    int type;
} Sector;

Sector sectors[NUM_SECTORS];

void generate_sector(Sector *sector) {
    int i, j, k;

    sector->x = rand() % SECTOR_SIZE;
    sector->y = rand() % SECTOR_SIZE;
    sector->z = rand() % SECTOR_SIZE;

    sector->type = rand() % 3; // 0 = empty, 1 = star, 2 = planet
}

void generate_universe() {
    int i;

    for (i = 0; i < NUM_SECTORS; i++) {
        generate_sector(&sectors[i]);
    }
}

void print_sector(Sector *sector) {
    printf("Sector %d: (%d, %d, %d), type %d\n", sector - sectors, sector->x, sector->y, sector->z, sector->type);
}

void print_universe() {
    int i;

    for (i = 0; i < NUM_SECTORS; i++) {
        print_sector(&sectors[i]);
    }
}

int main() {
    srand(time(NULL));

    generate_universe();
    print_universe();

    return 0;
}