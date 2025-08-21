//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10
#define MAX_LOCATIONS 5

typedef struct {
    char name[30];
    int collected;
} Item;

typedef struct {
    char name[30];
    char description[150];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

Location locations[MAX_LOCATIONS];
int current_location = 0;

void initialize_game() {
    strcpy(locations[0].name, "Dark Forest");
    strcpy(locations[0].description, "You find yourself in a dark forest. The trees loom above you, and shadows dance around.");
    strcpy(locations[0].items[0].name, "Ancient Amulet");
    locations[0].items[0].collected = 0;
    locations[0].item_count = 1;

    strcpy(locations[1].name, "Abandoned Castle");
    strcpy(locations[1].description, "You stand before the crumbling walls of an abandoned castle. You sense a presence inside.");
    strcpy(locations[1].items[0].name, "Mystic Scroll");
    locations[1].items[0].collected = 0;
    locations[1].item_count = 1;

    strcpy(locations[2].name, "Cavern of Echoes");
    strcpy(locations[2].description, "A vast cavern radiates an eerie echo. Stalactites hang precariously from above.");
    strcpy(locations[2].items[0].name, "Crystalline Gem");
    locations[2].items[0].collected = 0;
    locations[2].item_count = 1;

    strcpy(locations[3].name, "Enchanted Meadow");
    strcpy(locations[3].description, "A serene meadow carpeted with vibrant flowers. You hear whispers in the wind.");
    strcpy(locations[3].items[0].name, "Elixir of Life");
    locations[3].items[0].collected = 0;
    locations[3].item_count = 1;

    strcpy(locations[4].name, "Sorcerer's Lair");
    strcpy(locations[4].description, "The lair of a powerful sorcerer. Shadows lurk, and magic permeates the air.");
    locations[4].item_count = 0; // No items here
}

void display_location() {
    printf("\nYou are at: %s\n", locations[current_location].name);
    printf("%s\n", locations[current_location].description);
    for (int i = 0; i < locations[current_location].item_count; i++) {
        if (locations[current_location].items[i].collected == 0) {
            printf("You see a %s here.\n", locations[current_location].items[i].name);
        }
    }
}

void move_location(int new_location) {
    if (new_location >= 0 && new_location < MAX_LOCATIONS) {
        current_location = new_location;
        display_location();
    } else {
        printf("You cannot go that way.\n");
    }
}

int take_item(char *item_name) {
    for (int i = 0; i < locations[current_location].item_count; i++) {
        if (strcmp(locations[current_location].items[i].name, item_name) == 0 && 
            locations[current_location].items[i].collected == 0) {
            locations[current_location].items[i].collected = 1;
            printf("You have taken the %s.\n", item_name);
            return 1;
        }
    }
    printf("There is no %s here to take.\n", item_name);
    return 0;
}

void parse_command(char *input) {
    char command[20], argument[20];
    sscanf(input, "%s %s", command, argument);

    if (strcmp(command, "look") == 0) {
        display_location();
    } else if (strcmp(command, "go") == 0) {
        if (strcmp(argument, "forest") == 0) move_location(0);
        else if (strcmp(argument, "castle") == 0) move_location(1);
        else if (strcmp(argument, "cavern") == 0) move_location(2);
        else if (strcmp(argument, "meadow") == 0) move_location(3);
        else if (strcmp(argument, "lair") == 0) move_location(4);
        else printf("Unknown location.\n");
    } else if (strcmp(command, "take") == 0) {
        take_item(argument);
    } else {
        printf("Unknown command. Use 'look', 'go <location>', or 'take <item>'.\n");
    }
}

int main() {
    char input[MAX_INPUT];
    initialize_game();
    display_location();

    while (1) {
        printf("\nWhat will you do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        if (strcmp(input, "exit") == 0) break;
        parse_command(input);
    }

    printf("You have exited the game. Farewell, traveler.\n");
    return 0;
}