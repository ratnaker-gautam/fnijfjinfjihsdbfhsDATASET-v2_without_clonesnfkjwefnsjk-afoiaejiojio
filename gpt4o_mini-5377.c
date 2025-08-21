//GPT-4o-mini DATASET v1.0 Category: Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[20];
    int is_taken;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
    int is_visited;
} Room;

Room rooms[MAX_ROOMS];
int current_room = 0;

void init_rooms() {
    strcpy(rooms[0].description, "You are in a dark cave. There is an exit to the north.");
    strcpy(rooms[0].items[0].name, "torch");
    rooms[0].items[0].is_taken = 0;
    rooms[0].item_count = 1;
    rooms[0].is_visited = 0;

    strcpy(rooms[1].description, "You are in a bright forest clearing. There is a path leading east.");
    strcpy(rooms[1].items[0].name, "map");
    rooms[1].items[0].is_taken = 0;
    rooms[1].item_count = 1;
    rooms[1].is_visited = 0;

    strcpy(rooms[2].description, "You find yourself by a shimmering lake. The water looks inviting.");
    strcpy(rooms[2].items[0].name, "fishing rod");
    rooms[2].items[0].is_taken = 0;
    rooms[2].item_count = 1;
    rooms[2].is_visited = 0;

    strcpy(rooms[3].description, "You're on a path leading to an abandoned castle. Beware of the traps!");
    rooms[3].item_count = 0;
    rooms[3].is_visited = 0;

    strcpy(rooms[4].description, "Congratulations! You found the hidden treasure!");
    rooms[4].item_count = 0;
    rooms[4].is_visited = 0;
}

void print_current_room() {
    printf("\n%s\n", rooms[current_room].description);
    if (rooms[current_room].item_count > 0) {
        printf("You see a: \n");
        for (int i = 0; i < rooms[current_room].item_count; i++) {
            if(!rooms[current_room].items[i].is_taken) {
                printf("- %s\n", rooms[current_room].items[i].name);
            }
        }
    }
}

void take_item(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0 && !rooms[current_room].items[i].is_taken) {
            rooms[current_room].items[i].is_taken = 1;
            printf("You have taken the %s.\n", item_name);
            return;
        }
    }
    printf("There is no such item here to take.\n");
}

void move(char *direction) {
    if (strcmp(direction, "north") == 0 && current_room == 0) {
        current_room = 1;
    } else if (strcmp(direction, "east") == 0 && current_room == 1) {
        current_room = 2;
    } else if (strcmp(direction, "west") == 0 && current_room == 2) {
        current_room = 3;
    } else if (current_room == 3) {
        current_room = 4;
    } else {
        printf("You can't go that way.\n");
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char parameter[20];

    init_rooms();
    
    printf("Welcome to 'The Quest for the Lost Treasure'!\n");
    
    while (1) {
        print_current_room();

        printf("What will you do? (type 'help' for commands)\n");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline

        if (strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            printf("1. 'take <item>' - to take an item.\n");
            printf("2. 'go <direction>' - to move around (north, east, west).\n");
            printf("3. 'quit' - to exit the game.\n");
        } else if (strncmp(command, "take ", 5) == 0) {
            strcpy(parameter, command + 5);
            take_item(parameter);
        } else if (strncmp(command, "go ", 3) == 0) {
            strcpy(parameter, command + 3);
            move(parameter);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }

        if (current_room == 4) {
            printf("You found the treasure! Game Over.\n");
            break;
        }
    }
    
    return 0;
}