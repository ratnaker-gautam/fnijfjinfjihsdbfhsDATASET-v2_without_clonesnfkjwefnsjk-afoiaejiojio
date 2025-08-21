//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10

typedef struct {
    char name[32];
    int state; // 0 = off, 1 = on
} room_t;

room_t rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char *name) {
    if (num_rooms >= MAX_ROOMS) {
        printf("Error: Too many rooms.\n");
        return;
    }

    strcpy(rooms[num_rooms].name, name);
    rooms[num_rooms].state = 0;
    num_rooms++;
}

void print_rooms() {
    for (int i = 0; i < num_rooms; i++) {
        printf("%s: %s\n", rooms[i].name, rooms[i].state ? "on" : "off");
    }
}

void toggle_room(char *name) {
    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, name) == 0) {
            rooms[i].state = !rooms[i].state;
            break;
        }
    }
}

char *get_random_room() {
    int index = rand() % num_rooms;
    return rooms[index].name;
}

int main() {
    srand(time(NULL));

    add_room("Living Room");
    add_room("Kitchen");
    add_room("Bedroom");
    add_room("Bathroom");
    add_room("Office");

    print_rooms();

    toggle_room("Kitchen");
    toggle_room(get_random_room());

    printf("\n");
    print_rooms();

    return 0;
}