//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    char description[80];
    int n_exits;
    int exits[4]; // N, E, S, W
    int item;
} Room;

typedef struct {
    char name[20];
    char description[80];
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];

int player_location = 0;
int inventory[MAX_ITEMS];

void print_room(Room room) {
    printf("%s\n", room.name);
    printf("%s\n", room.description);

    if (room.item != -1) {
        printf("You see a %s here.\n", items[room.item].name);
    }

    if (room.n_exits > 0) {
        printf("Exits:");
        for (int i = 0; i < room.n_exits; i++) {
            printf(" %s", rooms[room.exits[i]].name);
        }
        printf("\n");
    }
}

void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i] != -1) {
            printf(" - %s\n", items[inventory[i]].name);
        }
    }
}

int main() {
    // Initialize rooms
    strcpy(rooms[0].name, "Foyer");
    strcpy(rooms[0].description, "You are in a small foyer. There is a door to the north.");
    rooms[0].n_exits = 1;
    rooms[0].exits[0] = 1;
    rooms[0].item = -1;

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You are in a large living room. There is a door to the south.");
    rooms[1].n_exits = 1;
    rooms[1].exits[0] = 0;
    rooms[1].item = 0;

    // Initialize items
    strcpy(items[0].name, "Key");
    strcpy(items[0].description, "A small, silver key.");

    // Game loop
    while (1) {
        print_room(rooms[player_location]);
        print_inventory();

        char input[80];
        printf("> ");
        fgets(input, 80, stdin);

        char *command = strtok(input, " ");

        if (strcmp(command, "go") == 0) {
            char *direction = strtok(NULL, " ");

            if (strcmp(direction, "north") == 0) {
                if (rooms[player_location].exits[0] != -1) {
                    player_location = rooms[player_location].exits[0];
                } else {
                    printf("There is no door in that direction.\n");
                }
            } else if (strcmp(direction, "east") == 0) {
                if (rooms[player_location].exits[1] != -1) {
                    player_location = rooms[player_location].exits[1];
                } else {
                    printf("There is no door in that direction.\n");
                }
            } else if (strcmp(direction, "south") == 0) {
                if (rooms[player_location].exits[2] != -1) {
                    player_location = rooms[player_location].exits[2];
                } else {
                    printf("There is no door in that direction.\n");
                }
            } else if (strcmp(direction, "west") == 0) {
                if (rooms[player_location].exits[3] != -1) {
                    player_location = rooms[player_location].exits[3];
                } else {
                    printf("There is no door in that direction.\n");
                }
            } else {
                printf("Invalid direction.\n");
            }
        } else if (strcmp(command, "get") == 0) {
            char *item_name = strtok(NULL, " ");

            for (int i = 0; i < MAX_ITEMS; i++) {
                if (strcmp(items[i].name, item_name) == 0) {
                    if (rooms[player_location].item == i) {
                        inventory[i] = i;
                        rooms[player_location].item = -1;
                        printf("You picked up the %s.\n", items[i].name);
                    } else {
                        printf("There is no %s here.\n", items[i].name);
                    }
                    break;
                }
            }
        } else if (strcmp(command, "use") == 0) {
            char *item_name = strtok(NULL, " ");

            for (int i = 0; i < MAX_ITEMS; i++) {
                if (strcmp(items[i].name, item_name) == 0) {
                    if (inventory[i] != -1) {
                        if (strcmp(items[i].name, "Key") == 0) {
                            if (rooms[player_location].n_exits == 1) {
                                rooms[player_location].n_exits = 2;
                                rooms[player_location].exits[1] = 2;
                                printf("You unlocked the door to the east.\n");
                            } else {
                                printf("There is no door to unlock here.\n");
                            }
                        } else {
                            printf("You can't use that here.\n");
                        }
                    } else {
                        printf("You don't have a %s.\n", items[i].name);
                    }
                    break;
                }
            }
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}