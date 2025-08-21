//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 3

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

void initialize_rooms(Room *rooms) {
    strcpy(rooms[0].description, "You are in a dark cave. A faint light glimmers to the north.");
    strcpy(rooms[1].description, "You find yourself in a beautiful garden. There is a hidden path to the west.");
    strcpy(rooms[2].description, "You are in a treasure room, but it's all locked up!");

    strcpy(rooms[0].items[0].name, "Glowing Stone");
    rooms[0].items[0].collected = 0;

    strcpy(rooms[1].items[0].name, "Mysterious Leaf");
    rooms[1].items[0].collected = 0;

    strcpy(rooms[2].items[0].name, "Golden Key");
    rooms[2].items[0].collected = 0;

    rooms[0].item_count = 1;
    rooms[1].item_count = 1;
    rooms[2].item_count = 1;
}

void display_intro() {
    printf("Welcome to 'Quest for the Golden Key'!\n");
    printf("Your objective is to collect items and unlock the treasure room.\n");
}

void display_room(Room room) {
    printf("\n%s\n", room.description);
    for (int i = 0; i < room.item_count; i++) {
        if (!room.items[i].collected) {
            printf("You see a %s here.\n", room.items[i].name);
        }
    }
}

void collect_item(Room *room) {
    for (int i = 0; i < room->item_count; i++) {
        if (!room->items[i].collected) {
            room->items[i].collected = 1;
            printf("You have collected a %s!\n", room->items[i].name);
            return;
        }
    }
    printf("There are no items to collect here.\n");
}

void change_room(int *current_room, char direction) {
    if (direction == 'n' && *current_room == 0) {
        *current_room = 1; // Move to garden
    } else if (direction == 'w' && *current_room == 1) {
        *current_room = 2; // Move to treasure room
    } else {
        printf("You cannot go that way!\n");
    }
}

int check_for_key(Room *rooms) {
    return rooms[2].items[0].collected; // Check if key is collected
}

void unlock_treasure() {
    printf("Congratulations! You unlocked the treasure!\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);
    display_intro();

    char input[10];
    int current_room = 0;

    while (1) {
        display_room(rooms[current_room]);
        printf("What do you want to do? (collect, north/n, west/w, exit): ");
        scanf("%s", input);

        if (strcmp(input, "collect") == 0) {
            collect_item(&rooms[current_room]);
        } else if (strcmp(input, "north") == 0 || strcmp(input, "n") == 0) {
            change_room(&current_room, 'n');
        } else if (strcmp(input, "west") == 0 || strcmp(input, "w") == 0) {
            change_room(&current_room, 'w');
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }

        if (check_for_key(rooms)) {
            unlock_treasure();
            break;
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}