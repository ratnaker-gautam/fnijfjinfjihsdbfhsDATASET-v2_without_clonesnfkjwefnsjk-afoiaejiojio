//GPT-4o-mini DATASET v1.0 Category: Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 3

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
    int hasMonster;
} Room;

typedef struct {
    char playerName[20];
    int treasuresCollected;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark and damp room. You see a rusty sword.");
    rooms[0].items[0] = (Item){"Rusty Sword", 10};
    rooms[0].itemCount = 1;
    rooms[0].hasMonster = 1;

    strcpy(rooms[1].description, "You find yourself in a small chamber filled with gold coins.");
    rooms[1].items[0] = (Item){"Gold Coin", 5};
    rooms[1].itemCount = 1;
    rooms[1].hasMonster = 0;

    strcpy(rooms[2].description, "You entered an ancient library. Old books lie scattered.");
    rooms[2].items[0] = (Item){"Ancient Tome", 15};
    rooms[2].itemCount = 1;
    rooms[2].hasMonster = 1;
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
    if (room.itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < room.itemCount; i++) {
            printf("- %s (Value: %d)\n", room.items[i].name, room.items[i].value);
        }
    } else {
        printf("There are no items here.\n");
    }
}

void encounterMonster(Player *player) {
    printf("A monster appears! You have a chance to escape!\n");
    if (rand() % 2) { // 50% chance to escape
        printf("You have successfully escaped the monster!\n");
    } else {
        printf("The monster catches you! You lose all your treasures!\n");
        player->treasuresCollected = 0;
    }
}

void startGame(Player *player, Room rooms[]) {
    char choice[20];
    int currentRoom = 0;

    printf("Welcome to the Dungeon Adventure!\n");
    printf("Enter your name: ");
    scanf("%s", player->playerName);
    player->treasuresCollected = 0;

    while (1) {
        printRoomDescription(rooms[currentRoom]);

        if (rooms[currentRoom].hasMonster) {
            encounterMonster(player);
        }

        printf("What do you want to do? (collect/next/exit): ");
        scanf("%s", choice);

        if (strcmp(choice, "collect") == 0 && rooms[currentRoom].itemCount > 0) {
            printf("You collected a %s!\n", rooms[currentRoom].items[0].name);
            player->treasuresCollected += rooms[currentRoom].items[0].value;
            rooms[currentRoom].itemCount = 0; // Item is collected
        } else if (strcmp(choice, "next") == 0) {
            currentRoom++;
            if (currentRoom >= MAX_ROOMS) {
                printf("You've reached the end of the dungeon!\n");
                break;
            }
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! You collected %d treasures.\n", player->treasuresCollected);
            break;
        } else {
            printf("Invalid choice or no items left to collect. Try again!\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    Player player;
    Room rooms[MAX_ROOMS];

    initializeRooms(rooms);
    startGame(&player, rooms);

    return 0;
}