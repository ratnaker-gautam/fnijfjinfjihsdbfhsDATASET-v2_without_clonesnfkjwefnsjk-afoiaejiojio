//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

typedef struct {
    char name[30];
    int health;
    int strength;
} Player;

typedef struct {
    char description[200];
    int dangerLevel;
} Room;

void initializePlayer(Player *player) {
    strcpy(player->name, "Adventurer");
    player->health = 100;
    player->strength = 10;
}

void initializeRoom(Room *room, char *description, int dangerLevel) {
    strcpy(room->description, description);
    room->dangerLevel = dangerLevel;
}

void printRoomDescription(Room *room) {
    printf("%s\n", room->description);
    if (room->dangerLevel > 0) {
        printf("Warning: This room has a danger level of %d!\n", room->dangerLevel);
    }
}

int attackMonster(Player *player) {
    int monsterHealth = 50;
    printf("You encountered a monster!\n");
    printf("You attack the monster!\n");
    monsterHealth -= player->strength;
    
    if (monsterHealth <= 0) {
        printf("You defeated the monster!\n");
        return 1; // Monster defeated
    } else {
        printf("The monster is still alive with %d health left!\n", monsterHealth);
        player->health -= 20; // Player takes damage
        printf("You take 20 damage, your health is now %d\n", player->health);
        return 0; // Monster still alive
    }
}

void navigateRooms(Room *room) {
    char input[MAX_INPUT];

    while (1) {
        printRoomDescription(room);
        printf("What do you want to do? (type 'fight' or 'exit')\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove the newline character

        if (strcasecmp(input, "fight") == 0) {
            int result = attackMonster(&room->dangerLevel);
            if (result == 1) {
                break; // Exiting the loop if monster is defeated
            }
            if (room->dangerLevel <= 0) {
                printf("You managed to escape the fight!\n");
                break;
            }
            if (room->dangerLevel > 100 || room->dangerLevel < 0) {
                printf("You are defeated! Game over!\n");
                exit(0);
            }
        } else if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the game...\n");
            exit(0);
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
}

int main() {
    Player player;
    Room room;

    initializePlayer(&player);
    initializeRoom(&room, "You are in a dimly lit cave. There are strange noises echoing around you.", 50);

    printf("Welcome to the Adventure Game!\n");
    printf("Your name is: %s\n", player.name);
    printf("Your initial health is: %d\n", player.health);
    printf("Your initial strength is: %d\n\n", player.strength);

    navigateRooms(&room);

    return 0;
}