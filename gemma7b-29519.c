//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int type;
    float presence;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"John Doe", 1, 1, 0.5},
    {"Mary Jane", 2, 2, 0.3},
    {"Peter Pan", 3, 3, 0.2},
    {"The Babbling Ghost", 4, 4, 0.6},
    {"The Disembodied Hand", 5, 5, 0.4},
    {"The Blood Countess", 6, 6, 0.3},
    {"The Phantom Bride", 7, 7, 0.2},
    {"The Dancing Demon", 8, 8, 0.5},
    {"The Whispering Witch", 9, 9, 0.4},
    {"The Corpse Bride", 10, 10, 0.6}
};

void haunt_house() {
    int i, j, r;
    time_t t;

    t = time(NULL);

    for (i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].presence = sin(t / ghosts[i].presence) * ghosts[i].presence;
    }

    for (r = 1; r <= 10; r++) {
        for (i = 0; i < MAX_GHOSTS; i++) {
            if (ghosts[i].room == r) {
                switch (ghosts[i].type) {
                    case 1:
                        printf("You hear a disembodied voice whispering your name.\n");
                        break;
                    case 2:
                        printf("A cold wind blows through the halls, carrying with it the scent of decaying roses.\n");
                        break;
                    case 3:
                        printf("The hairs on your arms stand on end as you feel a presence watching you.\n");
                        break;
                    case 4:
                        printf("A ghostly hand brushes against your skin, leaving behind a tingling sensation.\n");
                        break;
                    case 5:
                        printf("You hear the sound of footsteps echoing through the halls.\n");
                        break;
                    case 6:
                        printf("A chilling feeling washes over you, as if you are being watched by a malevolent force.\n");
                        break;
                    case 7:
                        printf("You see a ghostly figure wandering through the halls, its eyes burning with an unnatural glow.\n");
                        break;
                    case 8:
                        printf("The air becomes thick with the scent of blood and decay. You hear the sound of a bloodcurdling scream.\n");
                        break;
                    case 9:
                        printf("You feel a cold hand brush against your back, as if someone is trying to scare you.\n");
                        break;
                    case 10:
                        printf("The walls of the house crack and crumble around you, as a sense of dread and terror consumes you.\n");
                        break;
                }
            }
        }
    }
}

int main() {
    haunt_house();

    return 0;
}