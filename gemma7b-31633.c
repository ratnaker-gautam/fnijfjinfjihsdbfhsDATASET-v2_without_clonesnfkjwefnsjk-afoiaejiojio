//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GHOST_COUNT 5

typedef struct Ghost {
    char name[20];
    int room_num;
    float haunt_level;
} Ghost;

Ghost ghosts[GHOST_COUNT] = {
    {"Mr. Jones", 1, 8.5},
    {"Ms. Smith", 3, 7.2},
    {"Mr. Brown", 2, 9.0},
    {"Mrs. White", 4, 8.0},
    {"The Poltergeist", 5, 10.0}
};

void initialize_haunt(int room_num) {
    int i;
    for (i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].room_num == room_num) {
            ghosts[i].haunt_level++;
        }
    }
}

void simulate_haunt() {
    int i;
    for (i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].haunt_level > 0) {
            printf("%s has been spotted in room %d!\n", ghosts[i].name, ghosts[i].room_num);
        }
    }
}

int main() {
    int room_num;

    // Initialize the haunt level for each room
    initialize_haunt(1);
    initialize_haunt(3);
    initialize_haunt(2);
    initialize_haunt(4);
    initialize_haunt(5);

    // Simulate the haunt
    simulate_haunt();

    return 0;
}