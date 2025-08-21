//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int behavior;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 3, 1},
    {"Miss Emily", 2, 2, 1},
    {"Mr. Brown", 3, 1, 1},
    {"Mrs. Smith", 4, 3, 1},
    {"Mr. Gray", 5, 2, 0}
};

void simulate_haunted_house() {
    int i;
    time_t t;

    t = time(NULL);

    // Wake up ghosts
    for (i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active && ghosts[i].behavior) {
            printf("%s is awake and roaming the halls...\n", ghosts[i].name);
        }
    }

    // Ghostly activities
    switch (t % 3) {
        case 0:
            ghosts[0].room_num = 2;
            printf("%s has moved to room %d.\n", ghosts[0].name, ghosts[0].room_num);
            break;
        case 1:
            ghosts[1].behavior = 2;
            printf("%s is acting strangely.\n", ghosts[1].name);
            break;
        case 2:
            ghosts[2].is_active = 0;
            printf("%s has gone into hiding.\n", ghosts[2].name);
            break;
    }

    // Check if any ghosts are active
    for (i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active) {
            printf("WARNING: %s is still active!\n", ghosts[i].name);
        }
    }

    // Pause for effect
    printf("Press any key to continue...");
    getchar();
}

int main() {
    simulate_haunted_house();

    return 0;
}