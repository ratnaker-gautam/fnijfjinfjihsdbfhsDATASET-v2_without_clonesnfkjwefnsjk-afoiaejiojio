//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int is_takable;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
} Monster;

void initialize_room(Room *room, const char *name, const char *description) {
    strncpy(room->name, name, MAX_NAME_LENGTH);
    strncpy(room->description, description, MAX_DESCRIPTION_LENGTH);
    room->item_count = 0;
}

void add_item_to_room(Room *room, const char *item_name, const char *item_description, int is_takable) {
    if (room->item_count < MAX_ITEMS) {
        strncpy(room->items[room->item_count].name, item_name, MAX_NAME_LENGTH);
        strncpy(room->items[room->item_count].description, item_description, MAX_DESCRIPTION_LENGTH);
        room->items[room->item_count].is_takable = is_takable;
        room->item_count++;
    }
}

void display_room(const Room *room) {
    printf("You are in %s\n", room->name);
    printf("%s\n", room->description);
    if (room->item_count > 0) {
        printf("You see:\n");
        for (int i = 0; i < room->item_count; i++) {
            printf(" - %s: %s\n", room->items[i].name, room->items[i].description);
        }
    }
}

void combat(Monster *monster) {
    printf("A wild %s has appeared! It has %d health.\n", monster->name, monster->health);
    while (monster->health > 0) {
        printf("You attack the %s!\n", monster->name);
        monster->health -= rand() % 10 + 1; // Random damage between 1 and 10
        printf("The %s's health is now %d.\n", monster->name, monster->health);
        if (monster->health <= 0) {
            printf("You have defeated the %s!\n", monster->name);
            break;
        }
        printf("The %s attacks you!\n", monster->name);
        // Simplified health logic for the player, assumed fixed for example
        printf("You have taken damage!\n");
    }
}

int main() {
    srand(time(NULL));
    Room cave;
    Monster goblin = {"Goblin", 30};

    initialize_room(&cave, "Dark Cave", "A damp and gloomy cave with uneven stone walls.");
    add_item_to_room(&cave, "Torch", "A flickering torch that provides light.", 1);
    add_item_to_room(&cave, "Old Scroll", "An ancient scroll covered with mysterious symbols.", 0);

    char command[100];

    while (1) {
        display_room(&cave);
        printf("What do you want to do? ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "look") == 0) {
            display_room(&cave);
        } else if (strcmp(command, "take torch") == 0) {
            for (int i = 0; i < cave.item_count; i++) {
                if (strcmp(cave.items[i].name, "Torch") == 0 && cave.items[i].is_takable) {
                    printf("You have taken the %s.\n", cave.items[i].name);
                    cave.items[i] = cave.items[--cave.item_count]; // Remove item
                    break;
                }
            }
        } else if (strcmp(command, "read scroll") == 0) {
            printf("You read the scroll. It contains ancient secrets... but you can't understand them!\n");
        } else if (strcmp(command, "go") == 0) {
            printf("You venture deeper into the cave...\n");
            combat(&goblin);
        } else if (strcmp(command, "exit") == 0) {
            printf("You exit the cave. Thank you for playing!\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}