//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 20
#define MAX_ALIENS 30
#define MAX_EVENTS 40

typedef struct {
    char name[50];
    char description[100];
    int north;
    int south;
    int east;
    int west;
    int item;
    int alien;
    int event;
} Room;

typedef struct {
    char name[50];
    char description[100];
} Item;

typedef struct {
    char name[50];
    char description[100];
    int attack;
    int defense;
} Alien;

typedef struct {
    char name[50];
    char description[100];
    int choice1;
    int choice2;
} Event;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];
Alien aliens[MAX_ALIENS];
Event events[MAX_EVENTS];

void init_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].north = -1;
        rooms[i].south = -1;
        rooms[i].east = -1;
        rooms[i].west = -1;
        rooms[i].item = -1;
        rooms[i].alien = -1;
        rooms[i].event = -1;
    }
}

void init_items() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].description[0] = '\0';
    }
}

void init_aliens() {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].name[0] = '\0';
        aliens[i].description[0] = '\0';
        aliens[i].attack = 0;
        aliens[i].defense = 0;
    }
}

void init_events() {
    int i;
    for (i = 0; i < MAX_EVENTS; i++) {
        events[i].name[0] = '\0';
        events[i].description[0] = '\0';
        events[i].choice1 = -1;
        events[i].choice2 = -1;
    }
}

int main() {
    srand(time(NULL));

    init_rooms();
    init_items();
    init_aliens();
    init_events();

    // Add code here to create rooms, items, aliens, and events

    return 0;
}