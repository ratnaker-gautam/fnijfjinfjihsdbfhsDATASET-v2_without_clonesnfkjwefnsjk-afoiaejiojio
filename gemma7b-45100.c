//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: enthusiastic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_GOATS 10

typedef struct Ghost {
    char name[20];
    int haunt_loc;
    int attack_type;
    int strength;
} Ghost;

Ghost ghosts[MAX_GOATS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GOATS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].haunt_loc = -1;
        ghosts[i].attack_type = -1;
        ghosts[i].strength = -1;
    }
}

void addGhost(char *name, int haunt_loc, int attack_type, int strength) {
    for (int i = 0; i < MAX_GOATS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].haunt_loc = haunt_loc;
            ghosts[i].attack_type = attack_type;
            ghosts[i].strength = strength;
            return;
        }
    }
    printf("Error: No more ghosts can be added.\n");
}

void scare(Ghost *ghost) {
    switch (ghost->attack_type) {
        case 0:
            printf("The ghost whispers secrets in your ear.\n");
            break;
        case 1:
            printf("The ghost brushes against you, sending shivers down your spine.\n");
            break;
        case 2:
            printf("The ghost's cold hand touches your skin, leaving a tingling sensation.\n");
            break;
        case 3:
            printf("The ghost's voice screams through the halls, sending you fleeing.\n");
            break;
    }
    printf("You feel a wave of terror and dread.\n");
}

int main() {
    initializeGhosts();

    addGhost("The Bloody Countess", 3, 1, 8);
    addGhost("The Disembodied Hand", 5, 2, 6);
    addGhost("The Screaming Ghost", 7, 3, 9);

    srand(time(NULL));

    Ghost *ghost = &ghosts[rand() % MAX_GOATS];

    scare(ghost);

    return 0;
}