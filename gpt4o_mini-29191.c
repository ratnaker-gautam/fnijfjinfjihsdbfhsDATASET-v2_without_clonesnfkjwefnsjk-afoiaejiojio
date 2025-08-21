//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    char name[20];
    int health;
} Monster;

Room rooms[MAX_ROOMS];
Monster monsters[3];
int current_room = 0;

void init_game() {
    // Initializing rooms
    strcpy(rooms[0].description, "You are in the Entrance Hall. There are doors to the north and east.");
    strcpy(rooms[1].description, "You are in the Library. The dim light reveals shelves filled with dusty books.");
    strcpy(rooms[2].description, "You are in the Treasure Room. A golden chest shines in the corner.");
    strcpy(rooms[3].description, "You are in the Hall of Monsters. Shadows flit at the corners.");
    strcpy(rooms[4].description, "You are in the Dark Cell. The walls are damp and you hear strange sounds.");

    // Adding items to rooms
    strcpy(rooms[0].items[0].name, "Key");
    rooms[0].item_count = 1;

    strcpy(rooms[1].items[0].name, "Book");
    rooms[1].item_count = 1;

    strcpy(rooms[2].items[0].name, "Gold Coin");
    rooms[2].item_count = 1;

    // Initializing monsters
    strcpy(monsters[0].name, "Goblin");
    monsters[0].health = 30;

    strcpy(monsters[1].name, "Skeleton");
    monsters[1].health = 40;

    strcpy(monsters[2].name, "Dragon");
    monsters[2].health = 100;
}

void show_room() {
    printf("\n%s\n", rooms[current_room].description);
    if (rooms[current_room].item_count > 0) {
        printf("You see: ");
        for (int i = 0; i < rooms[current_room].item_count; i++) {
            printf("%s ", rooms[current_room].items[i].name);
        }
        printf("\n");
    }
}

void move(char direction) {
    if (direction == 'n' && current_room < MAX_ROOMS - 1) {
        current_room++;
        printf("You moved north.\n");
    } else if (direction == 'e' && current_room < MAX_ROOMS - 1) {
        current_room++;
        printf("You moved east.\n");
    } else {
        printf("You can't go that way.\n");
    }
}

void collect_item(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0) {
            printf("You collected: %s\n", item_name);
            rooms[current_room].items[i].collected = 1;
            rooms[current_room].item_count--;
            break;
        }
    }
}

void encounter_monster() {
    printf("A monster appeared!\n");
    printf("It's a %s with %d health!\n", monsters[rand() % 3].name, monsters[rand() % 3].health);
    printf("You defeated the monster!\n");
}

void start_game() {
    char command[20];
    init_game();
    while (1) {
        show_room();
        printf("Enter command (move [n/e], collect [item], fight, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "move", 4) == 0) {
            move(command[5]); // Move to 'n' or 'e'
        } else if (strncmp(command, "collect", 7) == 0) {
            collect_item(command + 8); // Collect item by name
        } else if (strcmp(command, "fight") == 0) {
            encounter_monster();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game.\n");
            break;
        } else {
            printf("Invalid command, try again.\n");
        }
    }
}

int main() {
    start_game();
    return 0;
}