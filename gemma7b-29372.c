//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int type;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Mr. Bartholomew", 1, 1, 1},
    {"Ms. Sophia", 2, 2, 1},
    {"Mr. Gomez", 3, 3, 1},
    {"Ms. Adams", 4, 4, 1},
    {"Mr. Jackson", 5, 5, 0}
};

void haunt_house() {
    int i, j, r;
    srand(time(NULL));

    for (i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].is_active) {
            r = rand() % 4;
            switch (r) {
                case 0:
                    printf("You hear a rustle in the hallway.\n");
                    break;
                case 1:
                    printf("You feel a cold hand brush against your skin.\n");
                    break;
                case 2:
                    printf("You hear a ghostly moan.\n");
                    break;
                case 3:
                    printf("You see a ghostly figure standing in the doorway.\n");
                    break;
            }
        }
    }
}

int main() {
    haunt_house();

    return 0;
}