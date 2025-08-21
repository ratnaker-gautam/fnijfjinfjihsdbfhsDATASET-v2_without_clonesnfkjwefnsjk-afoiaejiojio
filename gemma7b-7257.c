//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 5
#define GHOST_COUNT 3

typedef struct Ghost {
    char name[20];
    int room_num;
    int type;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
    {"Mr. Jones", 2, 1},
    {"Ms. Smith", 3, 2},
    {"Mr. Brown", 4, 1}
};

void enter_room(int room_num) {
    printf("You enter room %d.\n", room_num);
    switch (room_num) {
        case 1:
            printf("It is a dark and dusty hall.\n");
            break;
        case 2:
            printf("You hear footsteps in the hallway.\n");
            break;
        case 3:
            printf("You smell the scent of burning incense.\n");
            break;
        case 4:
            printf("A cold wind blows through the room.\n");
            break;
        case 5:
            printf("You see a ghostly figure standing in the center of the room.\n");
            break;
    }
}

void interact_with_ghost(Ghost *ghost) {
    printf("You encounter %s.\n", ghost->name);
    switch (ghost->type) {
        case 1:
            printf("He whispers secrets in your ear.\n");
            break;
        case 2:
            printf("She asks you questions.\n");
            break;
        case 3:
            printf("He tries to scare you.\n");
            break;
    }
}

int main() {
    int room_num;
    time_t t;

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random room number
    room_num = rand() % ROOM_COUNT + 1;

    // Enter the room
    enter_room(room_num);

    // Interact with the ghost
    interact_with_ghost(&ghosts[0]);

    return 0;
}