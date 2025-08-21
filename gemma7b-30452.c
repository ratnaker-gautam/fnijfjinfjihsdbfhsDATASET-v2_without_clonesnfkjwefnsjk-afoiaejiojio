//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5
#define MAX_SOUNDS 10

typedef struct Ghost {
    char name[20];
    int sound;
    int location;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mary", 3, 1},
    {"John", 5, 2},
    {"Alice", 2, 3},
    {"Bob", 4, 4},
    {"Tom", 1, 5}
};

void play_sound(int sound) {
    switch (sound) {
        case 1:
            printf("Sound 1\n");
            break;
        case 2:
            printf("Sound 2\n");
            break;
        case 3:
            printf("Sound 3\n");
            break;
        case 4:
            printf("Sound 4\n");
            break;
        case 5:
            printf("Sound 5\n");
            break;
    }
}

void haunt_house() {
    srand(time(NULL));
    int ghost_index = rand() % MAX_GHOSTS;
    Ghost ghost = ghosts[ghost_index];

    play_sound(ghost.sound);
    printf("Ghost: %s\n", ghost.name);
    printf("Location: %d\n", ghost.location);
}

int main() {
    haunt_house();

    return 0;
}