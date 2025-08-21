//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    int discovered;
} Item;

typedef struct {
    char description[256];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

Room rooms[5];
int current_room = 0;

void initialize_rooms() {
    // Room 0
    strcpy(rooms[0].description, "You enter a dimly lit cave. The air is cool and damp.");
    strcpy(rooms[0].items[0].name, "torch");
    rooms[0].items[0].discovered = 0;
    rooms[0].item_count = 1;

    // Room 1
    strcpy(rooms[1].description, "You find yourself in an ancient library. Dust fills the air.");
    strcpy(rooms[1].items[0].name, "book");
    rooms[1].items[0].discovered = 0;
    rooms[1].item_count = 1;

    // Room 2
    strcpy(rooms[2].description, "A dark forest surrounds you. Shadows move in the distance.");
    strcpy(rooms[2].items[0].name, "map");
    rooms[2].items[0].discovered = 0;
    rooms[2].item_count = 1;

    // Room 3
    strcpy(rooms[3].description, "You stand before an ancient castle's gate, overgrown with vines.");
    rooms[3].item_count = 0;

    // Room 4
    strcpy(rooms[4].description, "A tranquil fountain glows under the moonlight.");
    strcpy(rooms[4].items[0].name, "gem");
    rooms[4].items[0].discovered = 0;
    rooms[4].item_count = 1;
}

void look() {
    printf("%s\n", rooms[current_room].description);
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (!rooms[current_room].items[i].discovered) {
            printf("You see a %s.\n", rooms[current_room].items[i].name);
        }
    }
}

void take(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0 && !rooms[current_room].items[i].discovered) {
            printf("You have taken the %s.\n", item_name);
            rooms[current_room].items[i].discovered = 1;
            return;
        }
    }
    printf("There is no such item here.\n");
}

void move(int direction) {
    if (direction < 0 || direction > 4) {
        printf("You cannot move in that direction.\n");
        return;
    }
    current_room = direction;
    printf("You move to the next room.\n");
}

void help() {
    printf("Commands:\n");
    printf("look - Observe your surroundings\n");
    printf("take <item> - Take an item\n");
    printf("move <direction> - Move to another room (0-4)\n");
    printf("help - Show this help text\n");
}

int main() {
    char input[MAX_INPUT];
    char command[MAX_INPUT];
    char argument[MAX_INPUT];

    initialize_rooms();
    printf("Welcome to the Cryptic Adventure Game!\n");
    help();

    while (1) {
        look();
        printf("\nWhat would you like to do? ");
        fgets(input, MAX_INPUT, stdin);
        
        sscanf(input, "%s %s", command, argument);
        
        if (strcmp(command, "look") == 0) {
            // Looking is already handled in main loop
            continue;
        } else if (strcmp(command, "take") == 0) {
            take(argument);
        } else if (strcmp(command, "move") == 0) {
            move(atoi(argument));
        } else if (strcmp(command, "help") == 0) {
            help();
        } else {
            printf("Unknown command. Type 'help' for assistance.\n");
        }
    }

    return 0;
}