//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int age;
    float fear_level;
    int location_x;
    int location_y;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].age = 0;
        ghosts[i].fear_level = 0.0f;
        ghosts[i].location_x = 0;
        ghosts[i].location_y = 0;
    }
}

void spawnGhosts() {
    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = 'A' + i;
        ghosts[i].age = rand() % 100;
        ghosts[i].fear_level = rand() / (float)100;
        ghosts[i].location_x = rand() % 10;
        ghosts[i].location_y = rand() % 10;
    }
}

void hauntHouse() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost %c is hovering near (%d, %d)!\n", ghosts[i].name, ghosts[i].location_x, ghosts[i].location_y);
    }
}

int main() {
    initializeGhosts();
    spawnGhosts();
    hauntHouse();

    return 0;
}