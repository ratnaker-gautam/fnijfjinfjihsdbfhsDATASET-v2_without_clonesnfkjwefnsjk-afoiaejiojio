//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define MAX_OBJECTS 5
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_NAME_LEN * 5];
    int is_open;
} object;

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_NAME_LEN * 5];
    object objects[MAX_OBJECTS];
    int num_objects;
} room;

room rooms[NUM_ROOMS];

void generate_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        snprintf(rooms[i].name, MAX_NAME_LEN, "Room %d", i + 1);
        snprintf(rooms[i].description, MAX_NAME_LEN * 5, "This is room %d.", i + 1);
        rooms[i].num_objects = rand() % MAX_OBJECTS + 1;
        for (int j = 0; j < rooms[i].num_objects; j++) {
            snprintf(rooms[i].objects[j].name, MAX_NAME_LEN, "Object %d", j + 1);
            snprintf(rooms[i].objects[j].description, MAX_NAME_LEN * 5, "This is object %d.", j + 1);
            rooms[i].objects[j].is_open = rand() % 2;
        }
    }
}

void print_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d:\n", i + 1);
        printf("\t%s\n", rooms[i].description);
        for (int j = 0; j < rooms[i].num_objects; j++) {
            printf("\t\t%s: %s\n", rooms[i].objects[j].name, rooms[i].objects[j].description);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_rooms();
    print_rooms();
    return 0;
}