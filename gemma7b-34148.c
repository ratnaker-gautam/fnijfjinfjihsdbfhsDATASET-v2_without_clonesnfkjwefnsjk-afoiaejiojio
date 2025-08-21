//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int haunt_chance;
    int action_num;
} Ghost;

Ghost ghouls[MAX_GHOULS] = {
    {"Mr. Jones", 1, 80, 1},
    {"Ms. Smith", 2, 60, 2},
    {"Mr. Brown", 3, 70, 3},
    {"Ms. Johnson", 4, 50, 4},
    {"Mr. Gray", 5, 90, 5}
};

void haunt_house() {
    int i, j, rand_num;

    // Randomly choose a ghost to haunt
    rand_num = rand() % MAX_GHOULS;
    j = ghouls[rand_num].room_num;

    // Print the haunted room
    printf("You are in room %d.\n", j);

    // Check if the ghost haunts this room
    if (ghouls[rand_num].haunt_chance > rand() % 100) {
        // The ghost appears
        printf("Suddenly, you hear a noise and turn around to see a ghostly figure standing behind you.\n");

        // Choose a random action for the ghost
        switch (ghouls[rand_num].action_num) {
            case 1:
                printf("The ghost whispers secrets in your ear.\n");
                break;
            case 2:
                printf("The ghost tries to scare you by jumping out of the closet.\n");
                break;
            case 3:
                printf("The ghost tries to push you against the wall.\n");
                break;
            case 4:
                printf("The ghost throws a spectral object at you.\n");
                break;
            case 5:
                printf("The ghost disappears into thin air.\n");
                break;
        }
    }
}

int main() {
    int i;

    // Initialize the random number generator
    srand(time(NULL));

    // Haunt the house
    haunt_house();

    return 0;
}