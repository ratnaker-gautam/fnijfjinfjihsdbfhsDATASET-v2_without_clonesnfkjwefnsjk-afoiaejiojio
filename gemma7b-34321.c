//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room_num;
    int spooky_factor;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = -1;
        ghosts[i].spooky_factor = 0;
    }
}

void addGhost(char *name, int room_num, int spooky_factor) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room_num = room_num;
            ghosts[i].spooky_factor = spooky_factor;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

int main() {
    initializeGhosts();

    addGhost("Mr. Jones", 1, 8);
    addGhost("Mrs. Smith", 3, 6);
    addGhost("The Ghost of Room 5", 5, 10);

    srand(time(NULL));

    int current_room = rand() % 5 + 1;

    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room_num == current_room) {
            printf("You encounter %s in room %d.\n", ghosts[i].name, current_room);
            int scare_factor = ghosts[i].spooky_factor;
            for (int j = 0; j < scare_factor; j++) {
                printf("Boo!\n");
            }
        }
    }

    return 0;
}