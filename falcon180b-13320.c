//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define GHOSTS 3
#define ITEMS 5

int room[ROOMS] = {0};
int ghost[GHOSTS] = {0};
int item[ITEMS] = {0};

void init() {
    int i;
    for (i = 0; i < ROOMS; i++) {
        room[i] = rand() % ROOMS;
    }
    for (i = 0; i < GHOSTS; i++) {
        ghost[i] = rand() % ROOMS;
    }
    for (i = 0; i < ITEMS; i++) {
        item[i] = rand() % ROOMS;
    }
}

void print_room(int r) {
    if (r == room[0]) {
        printf("You are in the haunted house.\n");
    } else if (r == ghost[0]) {
        printf("There is a ghost here!\n");
    } else if (r == item[0]) {
        printf("You found an item!\n");
    } else {
        printf("This room is empty.\n");
    }
}

int main() {
    int r, g, i, choice;
    srand(time(NULL));
    init();

    while (1) {
        printf("Where do you want to go? ");
        scanf("%d", &choice);
        r = room[0];
        g = ghost[0];
        for (i = 0; i < choice; i++) {
            r = room[r];
        }
        if (r == g) {
            printf("You were caught by a ghost!\n");
            break;
        } else if (r == item[0]) {
            printf("You found an item!\n");
        } else {
            printf("This room is empty.\n");
        }
    }

    return 0;
}