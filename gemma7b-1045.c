//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int is_active;
    int sound_id;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 1, 1},
    {"Mrs. Smith", 2, 1, 2},
    {"Mr. Brown", 3, 0, 3},
    {"Miss Jane", 4, 0, 4},
    {"The Phantom", 5, 0, 5}
};

void generate_sound(int sound_id) {
    switch (sound_id) {
        case 1:
            printf("SOUND: Screaming\n");
            break;
        case 2:
            printf("SOUND: Footsteps\n");
            break;
        case 3:
            printf("SOUND: Moaning\n");
            break;
        case 4:
            printf("SOUND: Whispering\n");
            break;
        case 5:
            printf("SOUND: Phantom moaning\n");
            break;
    }
}

void haunt_house(void) {
    time_t t = time(NULL);
    srand(t);

    // Randomly activate ghosts
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].is_active = rand() % 2;
    }

    // Loop through rooms
    for (int i = 1; i <= 5; i++) {
        printf("You are in room %d.\n", i);

        // Check if a ghost is in the room
        for (int j = 0; j < MAX_GHOSTS; j++) {
            if (ghosts[j].room_num == i && ghosts[j].is_active) {
                printf("BOO! %s is here!\n", ghosts[j].name);
                generate_sound(ghosts[j].sound_id);
            }
        }
    }

    printf("You have escaped the haunted house!\n");
}

int main() {
    haunt_house();

    return 0;
}