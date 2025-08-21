//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack_power;
} Creature;

typedef struct {
    char description[200];
    Creature *creature;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack_power;
    int treasures_collected;
} Player;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark hallway. There are doors to the north and east.");
    strcpy(rooms[1].description, "You are in a damp, musty room. You see a treasure chest here.");
    strcpy(rooms[2].description, "You have entered a chamber filled with ancient inscriptions.");
    strcpy(rooms[3].description, "A spooky library with shelves full of dusty tomes surrounds you.");
    strcpy(rooms[4].description, "You find yourself in a room filled with eerie statues.");
    strcpy(rooms[5].description, "This room seems to be a storehouse of old weapons.");
    strcpy(rooms[6].description, "You step into a grand hall, where the walls are decorated with faded tapestries.");
    strcpy(rooms[7].description, "A singing sound echoes in this room. A magical creature may be nearby.");
    strcpy(rooms[8].description, "You enter a dark cell, and you feel a chill run down your spine.");
    strcpy(rooms[9].description, "You've found the exit! You can leave the dungeon!");

    rooms[1].creature = malloc(sizeof(Creature));
    rooms[1].creature->health = 20;
    rooms[1].creature->attack_power = 5;
    strcpy(rooms[1].creature->name, "Treasure Guardian");

    rooms[0].creature = NULL;
    rooms[2].creature = NULL;
    rooms[3].creature = NULL;
    rooms[4].creature = NULL;
    rooms[5].creature = NULL;
    rooms[6].creature = NULL;
    rooms[7].creature = NULL;
    rooms[8].creature = NULL;
    rooms[9].creature = NULL; // No creatures in these rooms
}

void attack(Creature *creature, Player *player) {
    printf("You attack the %s!\n", creature->name);
    creature->health -= player->attack_power;
    if (creature->health <= 0) {
        printf("You defeated the %s!\n", creature->name);
    } else {
        printf("The %s has %d health left!\n", creature->name, creature->health);
        player->health -= creature->attack_power;
        printf("The %s attacks you back! You have %d health left.\n", creature->name, player->health);
    }
}

void show_player_status(Player *player) {
    printf("Player: %s | Health: %d | Attack Power: %d | Treasures Collected: %d\n",
           player->name, player->health, player->attack_power, player->treasures_collected);
}

int main() {
    Room rooms[MAX_ROOMS];
    Player player;
    int current_room = 0;
    char command[50];

    // Initialize player
    strcpy(player.name, "Hero");
    player.health = 100;
    player.attack_power = 10;
    player.treasures_collected = 0;

    // Initialize rooms
    initialize_rooms(rooms);

    printf("Welcome to The Forgotten Dungeon!\n\n");

    while (1) {
        printf("\nYou are currently in the room: %s\n", rooms[current_room].description);
        show_player_status(&player);

        if (rooms[current_room].creature != NULL) {
            printf("A %s is here!\n", rooms[current_room].creature->name);
        }

        printf("Enter command (explore, attack, or check status): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "explore") == 0) {
            if (current_room < MAX_ROOMS - 1) {
                current_room++;
                printf("You bravely move to the next room.\n");
            } else {
                printf("You have reached the final room. You can exit now!\n");
            }
            
        } else if (strcmp(command, "attack") == 0 && rooms[current_room].creature != NULL) {
            attack(rooms[current_room].creature, &player);
            if (player.health <= 0) {
                printf("You have been defeated. Game Over!\n");
                break;
            }
            
            if (rooms[current_room].creature->health <= 0) {
                player.treasures_collected++;
                free(rooms[current_room].creature); // Free the guardian creature
                rooms[current_room].creature = NULL; // No more creatures in this room
            }
            
        } else if (strcmp(command, "check status") == 0) {
            show_player_status(&player);
        } else {
            printf("Invalid command, please try again.\n");
        }

        if (current_room == MAX_ROOMS - 1) {
            printf("You have successfully escaped the dungeon with %d treasures!\n", player.treasures_collected);
            break;
        }
    }

    return 0;
}