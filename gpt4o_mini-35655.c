//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Character;

typedef struct {
    char description[100];
    char item[MAX_ITEMS][NAME_LENGTH];
    int numItems;
} Room;

Character player;
Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dark cave. A faint light flickers in the distance.");
    strcpy(rooms[0].item[0], "torch");
    rooms[0].numItems = 1;

    strcpy(rooms[1].description, "You have entered an ancient temple. The air is thick with mystery.");
    strcpy(rooms[1].item[0], "amulet");
    rooms[1].numItems = 1;

    strcpy(rooms[2].description, "You find yourself in a lush forest. The sound of running water is nearby.");
    rooms[2].numItems = 0;

    strcpy(rooms[3].description, "You are in a deserted village. There are ruins all around you.");
    strcpy(rooms[3].item[0], "sword");
    rooms[3].numItems = 1;

    strcpy(rooms[4].description, "You stand before a towering castle. The gates are wide open, inviting you in.");
    rooms[4].numItems = 0;
}

void printRoom() {
    printf("Room: %s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].numItems > 0) {
        printf("Items in this room: ");
        for (int i = 0; i < rooms[currentRoom].numItems; i++) {
            printf("%s ", rooms[currentRoom].item[i]);
        }
        printf("\n");
    } else {
        printf("This room is empty.\n");
    }
}

void fight() {
    int monsterHealth = 30;
    printf("A monster appears! It has %d health.\n", monsterHealth);

    while (monsterHealth > 0 && player.health > 0) {
        printf("You attack the monster! (Damage: %d)\n", player.attack);
        monsterHealth -= player.attack;
        printf("Monster health: %d\n", monsterHealth);

        if (monsterHealth > 0) {
            int enemyAttack = rand() % 10 + 1;
            player.health -= enemyAttack;
            printf("The monster attacks you! (Damage: %d)\n", enemyAttack);
            printf("Your health: %d\n", player.health);
        }
    }

    if (player.health <= 0) {
        printf("You have been defeated by the monster! Game Over.\n");
        exit(0);
    } else {
        printf("You defeated the monster!\n");
    }
}

void collectItem(char *item) {
    if (rooms[currentRoom].numItems < MAX_ITEMS) {
        strcpy(rooms[currentRoom].item[rooms[currentRoom].numItems], item);
        rooms[currentRoom].numItems++;
        printf("You have collected a %s.\n", item);
    } else {
        printf("Inventory full, cannot collect %s.\n", item);
    }
}

void printStatus() {
    printf("Player Health: %d\tAttack: %d\n", player.health, player.attack);
}

int main() {
    srand(time(NULL));
    player.health = 100;
    player.attack = 10;
    strcpy(player.name, "Hero");

    initializeRooms();

    char command[20];
    printf("Welcome to the adventure, %s!\n", player.name);
    
    while (1) {
        printRoom();
        printStatus();
        printf("Enter command (explore, fight, collect [item], exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "explore") == 0) {
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
                printf("You move to the next room.\n");
            } else {
                printf("You have reached the end of the dungeon.\n");
            }
        } else if (strcmp(command, "fight") == 0) {
            fight();
        } else if (strncmp(command, "collect ", 8) == 0) {
            char *item = &command[8];
            collectItem(item);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }
    return 0;
}