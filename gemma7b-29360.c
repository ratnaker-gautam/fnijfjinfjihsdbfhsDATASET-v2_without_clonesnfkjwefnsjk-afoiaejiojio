//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int is_active;
    int timer;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 1, 0},
    {"Ms. Smith", 2, 1, 0},
    {"Mr. Brown", 3, 1, 0},
    {"Mrs. White", 4, 1, 0},
    {"Mr. Gray", 5, 1, 0}
};

void move_ghosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].timer++;

        if (ghosts[i].timer == ghosts[i].is_active) {
            ghosts[i].room++;

            if (ghosts[i].room == MAX_GHOSTS) {
                ghosts[i].room = 1;
            }

            ghosts[i].timer = 0;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].room = rand() % MAX_GHOSTS + 1;
    }

    move_ghosts();

    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost: %s, Room: %d\n", ghosts[i].name, ghosts[i].room);
    }

    return 0;
}