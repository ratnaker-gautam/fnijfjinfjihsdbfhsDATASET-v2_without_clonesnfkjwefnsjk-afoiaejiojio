//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MIN_ROOMS 5
#define MAX_ITEMS 5
#define MAX_EVENTS 10

typedef struct {
    char *name;
    char *description;
    int north;
    int south;
    int east;
    int west;
} Room;

typedef struct {
    char *name;
    char *description;
    int room;
} Item;

typedef struct {
    char *name;
    char *description;
    int room;
    int target;
    int effect;
} Event;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];
Event events[MAX_EVENTS];

int num_rooms = 0;
int num_items = 0;
int num_events = 0;

int player_room = 0;
int player_inventory[MAX_ITEMS] = {0};

void create_room(char *name, char *description) {
    rooms[num_rooms].name = strdup(name);
    rooms[num_rooms].description = strdup(description);
    rooms[num_rooms].north = -1;
    rooms[num_rooms].south = -1;
    rooms[num_rooms].east = -1;
    rooms[num_rooms].west = -1;
    num_rooms++;
}

void create_item(char *name, char *description, int room) {
    items[num_items].name = strdup(name);
    items[num_items].description = strdup(description);
    items[num_items].room = room;
    num_items++;
}

void create_event(char *name, char *description, int room, int target, int effect) {
    events[num_events].name = strdup(name);
    events[num_events].description = strdup(description);
    events[num_events].room = room;
    events[num_events].target = target;
    events[num_events].effect = effect;
    num_events++;
}

void print_room() {
    Room *room = &rooms[player_room];
    printf("You are in %s.\n", room->name);
    printf("%s\n", room->description);
    if (room->north != -1) {
        printf("To the north, you see %s.\n", rooms[room->north].name);
    }
    if (room->south != -1) {
        printf("To the south, you see %s.\n", rooms[room->south].name);
    }
    if (room->east != -1) {
        printf("To the east, you see %s.\n", rooms[room->east].name);
    }
    if (room->west != -1) {
        printf("To the west, you see %s.\n", rooms[room->west].name);
    }
    for (int i = 0; i < num_items; i++) {
        if (items[i].room == player_room) {
            printf("You see %s here.\n", items[i].name);
        }
    }
}

void print_inventory() {
    printf("You are carrying:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (player_inventory[i] != 0) {
            printf(" %s\n", items[player_inventory[i]].name);
        }
    }
}

void process_command(char *command) {
    if (strcmp(command, "north") == 0) {
        Room *room = &rooms[player_room];
        if (room->north != -1) {
            player_room = room->north;
            print_room();
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(command, "south") == 0) {
        Room *room = &rooms[player_room];
        if (room->south != -1) {
            player_room = room->south;
            print_room();
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(command, "east") == 0) {
        Room *room = &rooms[player_room];
        if (room->east != -1) {
            player_room = room->east;
            print_room();
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(command, "west") == 0) {
        Room *room = &rooms[player_room];
        if (room->west != -1) {
            player_room = room->west;
            print_room();
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(command, "look") == 0) {
        print_room();
    } else if (strcmp(command, "inventory") == 0) {
        print_inventory();
    } else if (strcmp(command, "quit") == 0) {
        exit(0);
    } else {
        printf("I do not understand that command.\n");
    }
}

int main() {
    srand(time(NULL));

    create_room("The Hallway", "A long, dark hallway stretches out before you. The air is cold and damp.");
    create_room("The Kitchen", "A small, windowless kitchen. The stove is cold and the sink is full of dirty dishes.");
    create_room("The Living Room", "A cozy living room with a couch, a TV, and a fireplace.");
    create_room("The Master Bedroom", "A large bedroom with a king-sized bed and a spacious closet.");
    create_room("The Guest Bedroom", "A small bedroom with a twin bed and a nightstand.");

    create_item("A key", "A small, silver key.", 0);
    create_item("A flashlight", "A small, black flashlight.", 1);
    create_item("A book", "A thick, leather-bound book.", 2);
    create_item("A sword", "A sharp, steel sword.", 3);
    create_item("A healing potion", "A small, glass vial filled with a red liquid.", 4);

    create_event("The door is locked.", "The door to the next room is locked.", 0, 1, 0);
    create_event("The flashlight is out of batteries.", "The flashlight is out of batteries.", 1, 1, 0);
    create_event("The book is in a foreign language.", "The book is written in a foreign language.", 2, 1, 0);
    create_event("The sword is too heavy to lift.", "The sword is too heavy to lift.", 3, 1, 0);
    create_event("The healing potion is poisonous.", "The healing potion is poisonous.", 4, 1, 0);

    player_room = 0;
    print_room();

    while (1) {
        char command[256];
        printf("> ");
        scanf("%s", command);
        process_command(command);
    }

    return 0;
}