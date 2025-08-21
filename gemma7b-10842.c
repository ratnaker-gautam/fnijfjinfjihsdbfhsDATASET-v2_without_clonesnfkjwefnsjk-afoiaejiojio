//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int spirit_level;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = 0;
        ghosts[i].spirit_level = 0;
    }
}

void addGhost(char *name, int room_num, int spirit_level) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room_num = room_num;
            ghosts[i].spirit_level = spirit_level;
            return;
        }
    }

    printf("Error: Unable to add ghost.\n");
}

void scareGhost(int room_num) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].room_num == room_num) {
            printf("You hear a scream from room %d.\n", ghosts[i].room_num);
            switch (ghosts[i].spirit_level) {
                case 1:
                    printf("A disembodied hand reaches out from the shadows.\n");
                    break;
                case 2:
                    printf("A cold wind blows through the halls, carrying the scent of decay.\n");
                    break;
                case 3:
                    printf("The hairs on your neck stand on end, and you feel a presence in the room.\n");
                    break;
                case 4:
                    printf("You hear voices whispering your name in your ear.\n");
                    break;
                case 5:
                    printf("You feel a hand on your shoulder, and your blood turns to ice.\n");
                    break;
            }
            return;
        }
    }

    printf("Error: No ghost found in that room.\n");
}

int main() {
    initializeGhosts();
    addGhost("John Doe", 1, 3);
    addGhost("Mary Smith", 3, 2);
    addGhost("Peter Jones", 4, 5);

    scareGhost(1);
    scareGhost(3);
    scareGhost(4);

    return 0;
}