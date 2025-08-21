//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int personality;
    int action;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mary", 1, 3, 2},
    {"John", 2, 1, 4},
    {"Alice", 3, 2, 1},
    {"Bob", 4, 1, 3},
    {"Tom", 5, 2, 4},
    {"Kate", 6, 1, 2},
    {"Ann", 7, 2, 3},
    {"Peter", 8, 1, 4},
    {"Sophia", 9, 2, 1},
    {"David", 10, 1, 3}
};

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].action = rand() % 3;
    }

    printf("Welcome to the Haunted House of Terror!\n");
    printf("Prepare to be spooked...\n");

    for (i = 0; i < MAX_GHOSTS; i++) {
        switch (ghosts[i].action) {
            case 0:
                printf("Ghost %s is whispering secrets...\n", ghosts[i].name);
                break;
            case 1:
                printf("Ghost %s is moving freely...\n", ghosts[i].name);
                break;
            case 2:
                printf("Ghost %s is lurking in the shadows...\n", ghosts[i].name);
                break;
        }
    }

    printf("Thank you for visiting the Haunted House of Terror!\n");
    return 0;
}