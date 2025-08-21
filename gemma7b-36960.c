//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = -1;
        ghosts[i].is_active = 0;
    }
}

void addGhost(char *name, int room_num) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room_num = room_num;
            ghosts[i].is_active = 1;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void haunt(int room_num) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room_num == room_num && ghosts[i].is_active) {
            printf("%s has been spotted in room %d.\n", ghosts[i].name, room_num);
        }
    }
}

int main() {
    initializeGhosts();

    addGhost("John Doe", 1);
    addGhost("Mary Smith", 2);
    addGhost("Peter Pan", 3);

    haunt(1);
    haunt(2);
    haunt(3);

    return 0;
}