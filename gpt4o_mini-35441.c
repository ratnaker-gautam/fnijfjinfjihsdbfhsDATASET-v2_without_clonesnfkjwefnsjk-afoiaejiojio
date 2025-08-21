//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10

typedef struct {
    char name[30];
    int weight;
} Item;

typedef struct {
    char name[30];
    char description[256];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

Room rooms[3];
int current_room;
Item player_inventory[MAX_ITEMS];
int inventory_count = 0;

void setup_rooms() {
    strcpy(rooms[0].name, "Dark Forest");
    strcpy(rooms[0].description, "You are in a dark forest. The trees tower over you, blocking out the light.");
    strcpy(rooms[1].name, "Mysterious Cave");
    strcpy(rooms[1].description, "You enter a damp cave, the air thick with moisture. You can hear the sound of dripping water.");
    strcpy(rooms[2].name, "Abandoned Castle");
    strcpy(rooms[2].description, "You stand before an ancient castle, its walls crumbling. A sense of foreboding fills the air.");

    strcpy(rooms[0].items[0].name, "Wooden Stick");
    rooms[0].items[0].weight = 1;
    rooms[0].item_count = 1;

    strcpy(rooms[1].items[0].name, "Shiny Gem");
    rooms[1].items[0].weight = 2;
    rooms[1].item_count = 1;

    strcpy(rooms[2].items[0].name, "Old Key");
    rooms[2].items[0].weight = 1;
    rooms[2].item_count = 1;
}

void print_current_room() {
    printf("\nYou are in the %s.\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
    printf("Items in this room:\n");
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        printf(" - %s (Weight: %d)\n", rooms[current_room].items[i].name, rooms[current_room].items[i].weight);
    }
}

void take_item(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0) {
            if (inventory_count < MAX_ITEMS) {
                player_inventory[inventory_count++] = rooms[current_room].items[i];
                printf("You have taken the %s.\n", item_name);
                
                // Remove the item from the room
                for (int j = i; j < rooms[current_room].item_count - 1; j++) {
                    rooms[current_room].items[j] = rooms[current_room].items[j + 1];
                }
                rooms[current_room].item_count--;
            } else {
                printf("Your inventory is full!\n");
            }
            return;
        }
    }
    printf("There is no %s in this room.\n", item_name);
}

void view_inventory() {
    printf("\nYour inventory contains:\n");
    for (int i = 0; i < inventory_count; i++) {
        printf(" - %s (Weight: %d)\n", player_inventory[i].name, player_inventory[i].weight);
    }
}

void change_room(int new_room) {
    if (new_room >= 0 && new_room < sizeof(rooms) / sizeof(Room)) {
        current_room = new_room;
        print_current_room();
    } else {
        printf("You cannot go that way.\n");
    }
}

int main() {
    char input[MAX_INPUT];
    
    setup_rooms();
    current_room = 0; // Start in the Dark Forest
    print_current_room();

    while (1) {
        printf("\nWhat would you like to do? (type 'quit' to exit) ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "take wooden stick") == 0) {
            take_item("Wooden Stick");
        } else if (strcmp(input, "take shiny gem") == 0) {
            take_item("Shiny Gem");
        } else if (strcmp(input, "take old key") == 0) {
            take_item("Old Key");
        } else if (strcmp(input, "view inventory") == 0) {
            view_inventory();
        } else if (strcmp(input, "go to cave") == 0) {
            change_room(1);
        } else if (strcmp(input, "go to forest") == 0) {
            change_room(0);
        } else if (strcmp(input, "go to castle") == 0) {
            change_room(2);
        } else {
            printf("I don't understand that command.\n");
        }
    }

    printf("Thank you for playing. Goodbye!\n");
    return 0;
}