//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int activity;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Alice", 1, 3},
    {"Bob", 2, 2},
    {"Charlie", 3, 1},
    {"Diana", 4, 3},
    {"Eve", 5, 2},
    {"Frank", 6, 1},
    {"Gertrude", 7, 3},
    {"Henry", 8, 2},
    {"Ian", 9, 1},
    {"Jane", 10, 3}
};

int main() {
    srand(time(NULL));
    int i, j, random_room, random_activity;
    char sound[20];

    for (i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost name: %s, room: %d, activity: %d\n", ghosts[i].name, ghosts[i].room, ghosts[i].activity);
    }

    printf("-----------------------------------------------------------------------\n");

    random_room = rand() % MAX_GHOSTS;
    random_activity = rand() % ghosts[random_room].activity;

    switch (random_activity) {
        case 1:
            sound[0] = 'A';
            sound[1] = 'B';
            sound[2] = 'C';
            break;
        case 2:
            sound[0] = 'D';
            sound[1] = 'E';
            sound[2] = 'F';
            break;
        case 3:
            sound[0] = 'G';
            sound[1] = 'H';
            sound[2] = 'I';
            break;
    }

    printf("A ghostly sound: %s\n", sound);

    return 0;
}