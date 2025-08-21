//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 10
#define MAX_NAME_SIZE 20

typedef struct {
    char name[MAX_NAME_SIZE];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
    int traps;
} Room;

void initialize_rooms(Room rooms[]);
void print_welcome_message();
void print_room_description(Room room);
void encounter_item(Room room);
void encounter_trap();
int random_number(int min, int max);

int main() {
    Room rooms[MAX_ROOMS];
    char command[20];
    int current_room = 0;
    int total_items_collected = 0;

    srand(time(NULL));
    initialize_rooms(rooms);
    print_welcome_message();

    while (1) {
        print_room_description(rooms[current_room]);
        encounter_item(rooms[current_room]);
        if (rooms[current_room].traps > 0) {
            encounter_trap();
            rooms[current_room].traps--;
            printf("You survived! You can continue exploring.\n");
        }
        
        printf("Command (explore, quit): ");
        scanf("%s", command);
        
        if (strcmp(command, "explore") == 0) {
            current_room = random_number(0, MAX_ROOMS - 1);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing! You collected %d items.\n", total_items_collected);
            break;
        } else {
            printf("Invalid command. Please type 'explore' or 'quit'.\n");
        }
    }

    return 0;
}

void initialize_rooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        snprintf(rooms[i].description, sizeof(rooms[i].description), 
                 "You are in room %d. It's dark and damp.", i + 1);
        rooms[i].item_count = random_number(1, MAX_ITEMS);
        rooms[i].traps = random_number(0, 1); // Each room has a possible trap
        for (int j = 0; j < rooms[i].item_count; j++) {
            snprintf(rooms[i].items[j].name, sizeof(rooms[i].items[j].name), 
                     "Item %d", j + 1);
            rooms[i].items[j].collected = 0;
        }
    }
}

void print_welcome_message() {
    printf("Welcome to the Dungeon Adventure Game!\n");
    printf("Explore rooms, collect items, and avoid traps!\n\n");
}

void print_room_description(Room room) {
    printf("%s\n", room.description);
}

void encounter_item(Room room) {
    for (int i = 0; i < room.item_count; i++) {
        if (room.items[i].collected == 0) {
            printf("You've found a %s!\n", room.items[i].name);
            room.items[i].collected = 1;
            printf("You pick it up.\n");
            return;
        }
    }
    printf("No items found in this room!\n");
}

void encounter_trap() {
    printf("You've triggered a trap! You must escape quickly!\n");
}

int random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}