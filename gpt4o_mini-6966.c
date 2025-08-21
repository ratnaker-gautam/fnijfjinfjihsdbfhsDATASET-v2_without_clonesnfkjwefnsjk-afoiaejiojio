//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_DESC_LENGTH 256
#define PLAYER_NAME_LENGTH 50

typedef struct {
    char description[ROOM_DESC_LENGTH];
    int hasMonster;
    int hasTreasure;
} Room;

typedef struct {
    char name[PLAYER_NAME_LENGTH];
    int currentRoom;
    int treasureCount;
} Player;

void initRooms(Room rooms[]) {
    const char *descriptions[MAX_ROOMS] = {
        "You find yourself in a dimly lit foyer with cobwebs in every corner.",
        "A cold breeze brushes past you as you enter the kitchen, where shadows seem to dance.",
        "The library is filled with dusty tomes, and you hear whispers from the pages.",
        "This is the dining room. The scent of rotten food lingers in the air.",
        "The bathroom looks untouched, yet you feel an inexplicable fear emanating from it.",
        "You are in a grand ballroom, where an old chandelier swings like an ominous pendulum.",
        "The hallway is narrow, with old portraits that seem to watch your every move.",
        "You step into a nursery. The silence is deafening, interrupted only by a distant lullaby.",
        "In the cellar, you find cracked jars filled with mysterious substances.",
        "An attic full of forgotten memories weighs heavily upon your soul."
    };
    
    srand(time(NULL)); // Seed for randomness

    for (int i = 0; i < MAX_ROOMS; ++i) {
        strncpy(rooms[i].description, descriptions[i], ROOM_DESC_LENGTH);
        rooms[i].hasMonster = rand() % 2; // Randomly place a monster
        rooms[i].hasTreasure = rand() % 2; // Randomly place treasure
    }
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
    if (room.hasMonster) {
        printf("A ghastly monster lurks in the shadows!\n");
    }
    if (room.hasTreasure) {
        printf("You see glittering treasure hidden away!\n");
    }
}

int enterRoom(Room *room, Player *player) {
    printf("\nEntering the room...\n");
    printRoomDescription(*room);
    
    if (room->hasMonster) {
        printf("You have encountered a monster! You must escape!\n");
        return 0; // Indicates failure
    }
    
    if (room->hasTreasure) {
        player->treasureCount++;
        printf("You've collected a piece of treasure! Total: %d\n", player->treasureCount);
        room->hasTreasure = 0; // Treasure can only be collected once
    }
    
    return 1; // Indicates success
}

void displayStats(Player player) {
    printf("\n%s's Current Status:\n", player.name);
    printf("Current Room: %d\n", player.currentRoom + 1);
    printf("Total Treasure: %d\n", player.treasureCount);
}

void movePlayer(Player *player, int direction) {
    int newRoom = player->currentRoom + direction;
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        player->currentRoom = newRoom;
    } else {
        printf("You cannot go that way!\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Player player;
    
    initRooms(rooms);
    
    printf("Enter your name, brave adventurer: ");
    fgets(player.name, PLAYER_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline
    player.currentRoom = 0;
    player.treasureCount = 0;

    printf("Welcome to the Haunted House, %s!\n", player.name);

    while (1) {
        displayStats(player);
        int success = enterRoom(&rooms[player.currentRoom], &player);
        
        if (!success) {
            printf("You fled back to safety!\n");
            movePlayer(&player, -1);
            continue;
        }

        printf("What would you like to do?\n");
        printf("1. Move to the next room\n");
        printf("2. Move to the previous room\n");
        printf("3. Exit the haunted house\n");

        int choice;
        scanf("%d", &choice);
        
        if (choice == 1) {
            movePlayer(&player, 1);
        } else if (choice == 2) {
            movePlayer(&player, -1);
        } else if (choice == 3) {
            printf("Exiting the haunted house. You survived!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}