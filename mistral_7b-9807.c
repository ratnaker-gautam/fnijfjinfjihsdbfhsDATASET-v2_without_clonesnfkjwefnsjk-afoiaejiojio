//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DOOR_OPENED 1
#define DOOR_CLOSED 0
#define GHOST_APPEARS 1
#define GHOST_DISAPPEARS 0
#define SOUND_ON 1
#define SOUND_OFF 0

typedef struct {
    int state;
} Door;

typedef struct {
    int state;
} Ghost;

typedef struct {
    int state;
} Sound;

void door_toggle(Door* door) {
    door->state = door->state == DOOR_OPENED ? DOOR_CLOSED : DOOR_OPENED;
}

void ghost_appear(Ghost* ghost) {
    ghost->state = GHOST_APPEARS;
}

void ghost_disappear(Ghost* ghost) {
    ghost->state = GHOST_DISAPPEARS;
}

void sound_on(Sound* sound) {
    sound->state = SOUND_ON;
}

void sound_off(Sound* sound) {
    sound->state = SOUND_OFF;
}

int main() {
    srand(time(NULL));

    Door door;
    door.state = DOOR_CLOSED;

    Ghost ghost;
    ghost.state = GHOST_DISAPPEARS;

    Sound sound;
    sound.state = SOUND_OFF;

    int num_visitors = 10;

    for (int i = 0; i < num_visitors; ++i) {
        printf("Visitor %d enters the haunted house...\n", i + 1);

        if (rand() % 2) {
            printf("The door creaks open.\n");
            door_toggle(&door);
        }

        if (door.state == DOOR_OPENED && rand() % 3 == 0) {
            printf("A ghost appears!\n");
            ghost_appear(&ghost);
        } else {
            printf("No ghost appears.\n");
            ghost_disappear(&ghost);
        }

        if (ghost.state == GHOST_APPEARS && rand() % 5 == 0) {
            printf("A spooky sound is heard!\n");
            sound_on(&sound);
        } else {
            printf("No sound is heard.\n");
            sound_off(&sound);
        }

        printf("Visitor %d leaves the haunted house.\n\n", i + 1);
    }

    return 0;
}