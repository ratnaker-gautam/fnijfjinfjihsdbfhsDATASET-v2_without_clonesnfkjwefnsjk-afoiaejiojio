//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_DOORS 4
#define NUM_BEDROOMS 3
#define NUM_STORIES 3

typedef struct {
    char name[20];
    int room;
    int door;
    int bedroom;
    int story;
} Room;

int main() {
    srand(time(0)); // Seed random number generator with current time

    Room rooms[NUM_ROOMS] = {
        {"Kitchen", 0, 0, 0, 0},
        {"Living Room", 1, 0, 0, 0},
        {"Dining Room", 2, 0, 0, 0},
        {"Bathroom", 3, 0, 0, 0},
        {"Bedroom", 0, 1, 1, 0},
        {"Attic", 0, 0, 0, 1},
        {"Basement", 0, 0, 0, 1},
        {"Closet", 0, 0, 0, 1},
        {"Hallway", 0, 0, 0, 2},
        {"Garden", 0, 0, 0, 2}
    };

    int doors[NUM_DOORS][NUM_ROOMS] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    int bedrooms[NUM_BEDROOMS] = {0, 0, 0};
    int stories[NUM_STORIES] = {0, 0, 0};

    int i, j, k, l;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("The house has %d rooms, %d doors, %d bedrooms, and %d stories.\n",
           NUM_ROOMS, NUM_DOORS, NUM_BEDROOMS, NUM_STORIES);

    for (i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d:\n", i + 1);
        printf("Name: %s\n", rooms[i].name);
        printf("Room Number: %d\n", rooms[i].room);
        printf("Door Number: %d\n", rooms[i].door);
        printf("Bedroom Number: %d\n", rooms[i].bedroom);
        printf("Story Number: %d\n\n", rooms[i].story);

        for (j = 0; j < NUM_DOORS; j++) {
            printf("Door %d:\n", j + 1);
            printf("Room Number: %d\n", doors[j][i]);
            printf("Door Number: %d\n\n", j + 1);
        }

        for (k = 0; k < NUM_BEDROOMS; k++) {
            printf("Bedroom %d:\n", k + 1);
            printf("Room Number: %d\n", bedrooms[k]);
            printf("Bedroom Number: %d\n\n", k + 1);
        }

        for (l = 0; l < NUM_STORIES; l++) {
            printf("Story %d:\n", l + 1);
            printf("Room Number: %d\n", stories[l]);
            printf("Story Number: %d\n\n", l + 1);
        }
    }

    return 0;
}