//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int state;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room_num = -1;
        ghosts[i].state = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        switch (ghosts[i].state) {
            case 0:
                ghosts[i].room_num = rand() % 5;
                ghosts[i].state = 1;
                break;
            case 1:
                ghosts[i].room_num = rand() % 5;
                ghosts[i].state = 2;
                break;
            case 2:
                ghosts[i].room_num = rand() % 5;
                ghosts[i].state = 0;
                break;
        }
    }
}

int main() {
    initializeGhosts();
    moveGhosts();

    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("%s is in room %d\n", ghosts[i].name, ghosts[i].room_num);
    }

    return 0;
}