//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int state;
    int timer;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 0, 0},
    {"Mrs. Smith", 2, 1, 0},
    {"Mr. Brown", 3, 0, 0},
    {"Ms. Johnson", 4, 1, 0},
    {"Mr. Gray", 5, 0, 0}
};

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].state = (ghosts[i].state == 0) ? 1 : 0;
        ghosts[i].timer++;
        if (ghosts[i].timer == ghosts[i].room) {
            ghosts[i].timer = 0;
            ghosts[i].room = (ghosts[i].room == 5) ? 1 : ghosts[i].room + 1;
        }
    }
}

void interactWithGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].state) {
            printf("Ghostly presence! You feel a cold wind blowing through your hair.\n");
            printf("You hear a disembodied voice whispering your name.\n");
            printf("Suddenly, a door slams shut.\n");
            printf("The hairs on your neck stand on end.\n");
            printf("You feel a presence brushing against you.\n");
            printf("You hear a scream from the next room.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    moveGhosts();
    interactWithGhosts();
    return 0;
}