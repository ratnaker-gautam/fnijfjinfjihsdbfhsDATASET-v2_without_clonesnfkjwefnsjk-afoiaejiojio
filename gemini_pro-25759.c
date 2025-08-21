//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <stdbool.h>

#define ROOM_COUNT 10
#define MAX_CONNECTIONS 4
#define MAX_ITEMS 10

typedef struct Room {
    char* name;
    struct Room* connections[MAX_CONNECTIONS];
    struct Item* items[MAX_ITEMS];
    int connection_count;
    int item_count;
} Room;

typedef struct Item {
    char* name;
    char* description;
} Item;

Room* rooms[ROOM_COUNT];
Item* items[MAX_ITEMS];
int current_room_index = 0;

void create_room(char* name) {
    Room* room = malloc(sizeof(Room));
    assert(room != NULL);
    room->name = name;
    room->connection_count = 0;
    room->item_count = 0;
    rooms[current_room_index++] = room;
}

void create_connection(int room1_index, int room2_index) {
    Room* room1 = rooms[room1_index];
    Room* room2 = rooms[room2_index];
    assert(room1->connection_count < MAX_CONNECTIONS);
    assert(room2->connection_count < MAX_CONNECTIONS);
    room1->connections[room1->connection_count++] = room2;
    room2->connections[room2->connection_count++] = room1;
}

void create_item(char* name, char* description) {
    Item* item = malloc(sizeof(Item));
    assert(item != NULL);
    item->name = name;
    item->description = description;
    items[current_room_index++] = item;
}

void add_item_to_room(int room_index, int item_index) {
    Room* room = rooms[room_index];
    Item* item = items[item_index];
    assert(room->item_count < MAX_ITEMS);
    room->items[room->item_count++] = item;
}

void print_room_description() {
    Room* room = rooms[current_room_index];
    printf("You are in the %s.\n", room->name);
    if (room->item_count > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->item_count; i++) {
            Item* item = room->items[i];
            printf(" * %s (%s)\n", item->name, item->description);
        }
    }
    if (room->connection_count > 0) {
        printf("Exits:\n");
        for (int i = 0; i < room->connection_count; i++) {
            Room* connected_room = room->connections[i];
            printf(" * %s\n", connected_room->name);
        }
    }
}

void process_input() {
    char input[100];
    printf("> ");
    scanf("%s", input);
    if (strcmp(input, "go") == 0) {
        char direction[100];
        scanf("%s", direction);
        for (int i = 0; i < rooms[current_room_index]->connection_count; i++) {
            Room* connected_room = rooms[current_room_index]->connections[i];
            if (strcmp(connected_room->name, direction) == 0) {
                current_room_index = i;
                print_room_description();
                return;
            }
        }
        printf("Invalid direction.\n");
    } else if (strcmp(input, "look") == 0) {
        print_room_description();
    } else if (strcmp(input, "quit") == 0) {
        exit(0);
    } else {
        printf("Invalid command.\n");
    }
}

int main() {
    srand(time(NULL));
    create_room("Foyer");
    create_room("Living Room");
    create_room("Dining Room");
    create_room("Kitchen");
    create_room("Master Bedroom");
    create_room("Guest Bedroom");
    create_room("Bathroom");
    create_room("Attic");
    create_room("Basement");

    create_connection(0, 1);
    create_connection(0, 2);
    create_connection(1, 3);
    create_connection(2, 4);
    create_connection(4, 5);
    create_connection(5, 6);
    create_connection(6, 7);
    create_connection(7, 8);
    create_connection(8, 9);

    create_item("Key", "A small key that unlocks the door to the Master Bedroom.");
    create_item("Sword", "A sharp sword that can be used to defend yourself.");
    create_item("Potion", "A healing potion that can restore your health.");
    create_item("Book", "A book that contains ancient secrets.");
    create_item("Doll", "A creepy doll that seems to be watching you.");

    add_item_to_room(0, 0);
    add_item_to_room(1, 1);
    add_item_to_room(2, 2);
    add_item_to_room(3, 3);
    add_item_to_room(4, 4);

    print_room_description();

    while (true) {
        process_input();
    }

    return 0;
}