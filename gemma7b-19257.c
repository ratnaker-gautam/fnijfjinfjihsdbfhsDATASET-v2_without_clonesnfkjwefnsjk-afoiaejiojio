//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int state;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Mr. Bartholomew", 1, 0},
    {"Miss Abigail", 2, 1},
    {"The Phantom", 3, 0},
    {"The Bloody Countess", 4, 1},
    {"The Babbling Ghost", 5, 0}
};

void haunt_house(int room_num) {
    int i;
    for (i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room_num == room_num) {
            switch (ghosts[i].state) {
                case 0:
                    printf("You hear whispers in the hallway.\n");
                    break;
                case 1:
                    printf("You smell burning incense and hear ghostly footsteps.\n");
                    break;
                case 2:
                    printf("You see a ghostly figure standing in the doorway.\n");
                    break;
                case 3:
                    printf("You hear voices chanting your name.\n");
                    break;
            }
        }
    }
}

int main() {
    int room_num;
    srand(time(NULL));

    // Generate a random room number
    room_num = rand() % MAX_GHOULS + 1;

    // Haunt the house
    haunt_house(room_num);

    return 0;
}