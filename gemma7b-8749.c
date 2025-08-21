//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int age;
    float location[2];
    int mood;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mary", 24, {0.0f, 0.0f}, 0},
    {"John", 32, {1.0f, 0.0f}, 1},
    {"Alice", 18, {0.0f, 1.0f}, 2},
    {"Bob", 42, {1.0f, 1.0f}, 3},
    {"Tom", 28, {0.0f, 1.0f}, 4}
};

void haunt(Ghost *ghost) {
    switch (ghost->mood) {
        case 0:
            printf("Ghost: %s is wandering freely.\n", ghost->name);
            break;
        case 1:
            printf("Ghost: %s is angry and screaming.\n", ghost->name);
            break;
        case 2:
            printf("Ghost: %s is mischievous and playing tricks.\n", ghost->name);
            break;
        case 3:
            printf("Ghost: %s is sad and lonely.\n", ghost->name);
            break;
        case 4:
            printf("Ghost: %s is mysterious and unknown.\n", ghost->name);
            break;
    }
}

int main() {
    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].mood = rand() % 5;
    }

    for (int i = 0; i < MAX_GHOSTS; i++) {
        haunt(&ghosts[i]);
    }

    return 0;
}