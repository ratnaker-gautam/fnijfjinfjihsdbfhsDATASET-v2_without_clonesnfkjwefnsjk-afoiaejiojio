//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EGG_TAG 13
#define NUM_EGGS 10

int eggs[NUM_EGGS];

void initialize_eggs(void) {
    int i;

    srand(time(NULL));
    for (i = 0; i < NUM_EGGS; i++) {
        eggs[i] = rand() % 100 + 1;
        printf("Egg %d initialized with tag %d and weight %d.\n", i + 1, i + 1, eggs[i]);
    }
}

int find_egg(void) {
    int i;

    for (i = 0; i < NUM_EGGS; i++) {
        if (eggs[i] == EGG_TAG) {
            return i;
        }
    }

    return -1;
}

int main(void) {
    int egg_location;

    initialize_eggs();

    printf("\n***** Warehouse Management System *****\n");
    printf("* Searching for Eggy McEggface, the legendary egg...\n");

    egg_location = find_egg();

    if (egg_location != -1) {
        printf("* Eggy McEggface, the legendary egg, has been found in the WMS!\n");
        printf("* Location: Egg rack %d\n", egg_location + 1);
    } else {
        printf("* Eggy McEggface, the elusive egg, is still hiding in the WMS. Keep searching!\n");
    }

    return 0;
}