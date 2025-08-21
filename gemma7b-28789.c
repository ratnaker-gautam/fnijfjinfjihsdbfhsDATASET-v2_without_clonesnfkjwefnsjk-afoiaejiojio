//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = -1;
        ghosts[i].is_active = 0;
    }
}

void addGhost(char *name, int room_num) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room_num = room_num;
            ghosts[i].is_active = 1;
            return;
        }
    }

    printf("Error: Unable to add ghost.\n");
}

int main() {
    initializeGhosts();

    addGhost("Mr. Jones", 1);
    addGhost("Miss Smith", 2);
    addGhost("The Poltergeist", 3);

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int room_num = rand() % MAX_GHOSTS + 1;
        ghosts[room_num - 1].is_active = 1;
    }

    printf("The haunted house simulator is running...\n");

    while (1) {
        int room_num = rand() % MAX_GHOSTS + 1;
        if (ghosts[room_num - 1].is_active) {
            printf("Ghostly presence detected in room %d!\n", room_num);
        }
    }
}