//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 5
#define GHOST_COUNT 3

typedef struct Ghost {
    char name[20];
    int room_num;
    int active;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
    {"Sarah", 2, 1},
    {"John", 3, 1},
    {"Mary", 4, 1}
};

void enter_room(int room_num) {
    printf("You enter room %d.\n", room_num);
    sleep(1);
    printf("The room is dark and empty.\n");
    sleep(1);
    // Check if there is a ghost in the room
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].room_num == room_num && ghosts[i].active) {
            printf("Suddenly, you hear a noise and feel a presence in the room.\n");
            sleep(1);
            printf("You hear footsteps and the sound of ghostly voices.\n");
            sleep(1);
            printf("You are trapped in the haunted house.\n");
            exit(0);
        }
    }
    printf("You are safe in this room.\n");
    sleep(1);
}

int main() {
    int room_num;

    // Seed the random number generator
    srand(time(NULL));

    // Choose a random room
    room_num = rand() % ROOM_COUNT + 1;

    // Enter the room
    enter_room(room_num);

    return 0;
}