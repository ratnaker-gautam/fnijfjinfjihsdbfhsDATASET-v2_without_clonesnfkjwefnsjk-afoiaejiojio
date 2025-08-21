//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int haunt_level;
    float location_x;
    float location_y;
    float rotation;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].haunt_level = 0;
        ghosts[i].location_x = 0.0f;
        ghosts[i].location_y = 0.0f;
        ghosts[i].rotation = 0.0f;
    }
}

void spawnGhost(int haunt_level, float x, float y, float rotation) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            ghosts[i].name[0] = 'A' + i;
            ghosts[i].haunt_level = haunt_level;
            ghosts[i].location_x = x;
            ghosts[i].location_y = y;
            ghosts[i].rotation = rotation;
            return;
        }
    }
    return;
}

void haunt(Ghost *ghost) {
    switch (ghost->haunt_level) {
        case 1:
            printf("You hear a rustling in the hallway.\n");
            break;
        case 2:
            printf("You feel a cold hand brush against your skin.\n");
            break;
        case 3:
            printf("You hear a disembodied voice whispering your name.\n");
            break;
        case 4:
            printf("You see a ghostly figure standing in the doorway.\n");
            break;
        case 5:
            printf("You feel the presence of death.\n");
            break;
    }
}

int main() {
    initializeGhosts();
    spawnGhost(3, 2.0f, 3.0f, 0.2f);
    spawnGhost(2, 4.0f, 2.0f, 0.4f);
    spawnGhost(1, 1.0f, 4.0f, 0.6f);

    for (int i = 0; i < MAX_GHOSTS; i++) {
        haunt(&ghosts[i]);
    }

    return 0;
}