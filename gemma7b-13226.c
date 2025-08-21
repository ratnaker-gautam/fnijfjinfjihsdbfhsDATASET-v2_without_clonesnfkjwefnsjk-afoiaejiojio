//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room_num;
    int health;
    int action_type;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = 0;
        ghosts[i].health = 100;
        ghosts[i].action_type = 0;
    }
}

void generateGhostActions() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        switch (ghosts[i].action_type) {
            case 0:
                ghosts[i].action_type = rand() % 3;
                break;
            case 1:
                ghosts[i].health -= rand() % 10;
                break;
            case 2:
                ghosts[i].room_num = rand() % 5;
                break;
        }
    }
}

int main() {
    initializeGhosts();
    generateGhostActions();

    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("%s is in room %d with health %d.\n", ghosts[i].name, ghosts[i].room_num, ghosts[i].health);
    }

    return 0;
}