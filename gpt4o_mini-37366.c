//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

void print_welcome() {
    printf("Welcome to the Dungeon Adventure!\n");
    printf("You find yourself in a dark dungeon. Can you escape?\n");
}

void print_instructions() {
    printf("Instructions:\n");
    printf("Type 'look' to look around.\n");
    printf("Type 'take [item]' to collect an item.\n");
    printf("Type 'use [item]' to use an item.\n");
    printf("Type 'exit' to leave the game.\n");
}

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a damp, dark room. There is a rusty sword here.");
    strcpy(rooms[1].description, "You are in a narrow hallway. There is a treasure chest here.");
    strcpy(rooms[2].description, "You are in a small chamber. There is a mysterious potion here.");

    strcpy(rooms[0].items[0].name, "sword");
    rooms[0].items[0].collected = 0;
    strcpy(rooms[1].items[0].name, "chest");
    rooms[1].items[0].collected = 0;
    strcpy(rooms[2].items[0].name, "potion");
    rooms[2].items[0].collected = 0;
}

void look_around(Room *current_room) {
    printf("%s\n", current_room->description);
    for (int i = 0; i < current_room->item_count; i++) {
        if (!current_room->items[i].collected) {
            printf("You see a %s.\n", current_room->items[i].name);
        }
    }
}

void take_item(Room *current_room, char *item_name) {
    for (int i = 0; i < current_room->item_count; i++) {
        if (strcmp(current_room->items[i].name, item_name) == 0 && !current_room->items[i].collected) {
            current_room->items[i].collected = 1;
            printf("You have taken the %s.\n", item_name);
            return;
        }
    }
    printf("Item not found or already collected.\n");
}

void use_item(char *action, char *item_name) {
    if (strcmp(item_name, "potion") == 0) {
        printf("You use the potion and feel rejuvenated!\n");
    } else {
        printf("You can't use the %s.\n", item_name);
    }
}

int main() {
    Room rooms[3];
    int current_room_index = 0;
    char input[MAX_INPUT];

    print_welcome();
    print_instructions();
    initialize_rooms(rooms);

    rooms[0].item_count = 1;
    rooms[1].item_count = 1;
    rooms[2].item_count = 1;

    while (1) {
        printf("\nWhat would you like to do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(input, "look") == 0) {
            look_around(&rooms[current_room_index]);
        } else if (strncmp(input, "take ", 5) == 0) {
            char item_name[20];
            sscanf(input + 5, "%s", item_name);
            take_item(&rooms[current_room_index], item_name);
        } else if (strncmp(input, "use ", 4) == 0) {
            char item_name[20];
            sscanf(input + 4, "%s", item_name);
            use_item(input, item_name);
        } else {
            printf("Invalid command. Try again.\n");
        }

        // Example of moving to the next room - you can expand this logic
        if (current_room_index < 2 && strncmp(input, "move", 4) == 0) {
            current_room_index++;
            printf("You move to the next room.\n");
        }
    }

    return 0;
}