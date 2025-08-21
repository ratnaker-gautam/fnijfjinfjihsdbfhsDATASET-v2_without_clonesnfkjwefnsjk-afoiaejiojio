//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int frequency;
    int behavior;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 3, 1},
    {"Mrs. Smith", 2, 2, 2},
    {"Mr. Brown", 3, 4, 3},
    {"Ms. Johnson", 4, 3, 2},
    {"Mr. White", 5, 2, 1}
};

void haunt(int room) {
    int i;
    for (i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].room == room) {
            switch (ghosts[i].behavior) {
                case 1:
                    printf("You hear a disembodied voice echoing through the halls.\n");
                    break;
                case 2:
                    printf("You feel a cold hand brush against your skin.\n");
                    break;
                case 3:
                    printf("You see a ghostly figure hovering near you.\n");
                    break;
            }
        }
    }
}

int main() {
    int room;

    printf("Welcome to the Haunted House Simulator!\n");

    // Generate a random room number
    srand(time(NULL));
    room = rand() % 5 + 1;

    // Haunt the room
    haunt(room);

    printf("Thank you for visiting the Haunted House Simulator!\n");

    return 0;
}