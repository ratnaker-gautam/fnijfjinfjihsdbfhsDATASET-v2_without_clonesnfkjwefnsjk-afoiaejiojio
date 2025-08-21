//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost Ghost;
struct Ghost {
    char name[20];
    int room;
    int action;
};

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].action = -1;
    }
}

void addGhost(char *name, int room, int action) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room = room;
            ghosts[i].action = action;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void simulateHauntedHouse() {
    time_t t;
    srand(time(NULL));

    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] != '\0') {
            switch (ghosts[i].action) {
                case 0:
                    printf("%s is wandering the halls.\n", ghosts[i].name);
                    break;
                case 1:
                    printf("%s is moving towards you.\n", ghosts[i].name);
                    break;
                case 2:
                    printf("%s is whispering secrets.\n", ghosts[i].name);
                    break;
                case 3:
                    printf("%s is attacking.\n", ghosts[i].name);
                    break;
            }
        }
    }
}

int main() {
    initializeGhosts();
    addGhost("John Doe", 1, 1);
    addGhost("Mary Smith", 2, 2);
    addGhost("Bob Johnson", 3, 0);

    simulateHauntedHouse();

    return 0;
}