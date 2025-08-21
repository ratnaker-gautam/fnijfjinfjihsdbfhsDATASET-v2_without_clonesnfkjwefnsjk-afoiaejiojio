//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOM 10
#define MAX_DESC_LEN 100
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_DESC_LEN];
    char description[MAX_DESC_LEN];
    int hasMonster;
    int itemCount;
    char items[MAX_ITEMS][MAX_DESC_LEN];
} Room;

typedef struct {
    char name[MAX_DESC_LEN];
    int health;
} Player;

void initializeRooms(Room rooms[]) {
    // Defining rooms in the haunted house
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A dark and dusty entrance with a creaky door.");
    rooms[0].hasMonster = 1; // There is a monster
    rooms[0].itemCount = 1;
    strcpy(rooms[0].items[0], "old key");

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "Shelves filled with ancient books and a flickering candle.");
    rooms[1].hasMonster = 0; // No monster
    rooms[1].itemCount = 1;
    strcpy(rooms[1].items[0], "spell book");

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "A long table with rotting food and ghostly apparitions.");
    rooms[2].hasMonster = 1; // There is a monster
    rooms[2].itemCount = 2;
    strcpy(rooms[2].items[0], "silver fork");
    strcpy(rooms[2].items[1], "ghostly wine");

    // Additional rooms can be defined similarly...
}

void printRoomDescription(Room room) {
    printf("\nYou are in the %s\n", room.name);
    printf("%s\n", room.description);
    if(room.hasMonster) {
        printf("Beware! There's a monster lurking here!\n");
    }
    if(room.itemCount > 0) {
        printf("You can see: ");
        for(int i = 0; i < room.itemCount; i++) {
            printf("%s", room.items[i]);
            if (i < room.itemCount - 1) printf(", ");
        }
        printf(".\n");
    }
}

int encounterMonster(Player *player) {
    printf("You encountered a monster! Prepare to fight!\n");
    player->health -= 20; // Monster attacks and reduces health
    printf("You now have %d health left.\n", player->health);
    return player->health > 0; // Return true if player is still alive
}

void playGame() {
    Room rooms[MAX_ROOM];
    Player player = {"Adventurer", 100}; // Player starts with 100 health
    int currentRoomIndex = 0;

    initializeRooms(rooms);

    while (player.health > 0) {
        printRoomDescription(rooms[currentRoomIndex]);

        char action[10];
        printf("What do you want to do? (inspect, leave, or quit): ");
        scanf("%s", action);

        if (strcmp(action, "inspect") == 0) {
            if (rooms[currentRoomIndex].hasMonster) {
                if (!encounterMonster(&player)) {
                    printf("You have been defeated by the monster!\n");
                    break;
                }
            } else {
                printf("You found nothing suspicious in this room.\n");
            }
        } else if (strcmp(action, "leave") == 0) {
            printf("Which room do you want to go to? (1: Library, 2: Dining): ");
            int choice;
            scanf("%d", &choice);
            currentRoomIndex = choice - 1; // Update current room index
            if (currentRoomIndex < 0 || currentRoomIndex >= MAX_ROOM) {
                printf("Invalid room choice! Staying in the current room.\n");
                currentRoomIndex = 0; // Stay in the current room
            }
        } else if (strcmp(action, "quit") == 0) {
            printf("You chose to leave the haunted house. Goodbye!\n");
            break;
        } else {
            printf("Invalid action! Try again.\n");
        }
    }

    if (player.health <= 0) {
        printf("Game Over! You have succumbed to the horrors of the haunted house.\n");
    } else {
        printf("Thanks for playing the Haunted House Simulator!\n");
    }
}

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Can you survive the spooky adventures?\n");
    playGame();
    return 0;
}