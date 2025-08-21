//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_ITEMS 5
#define NUM_ROOMS 5

typedef struct {
    char name[50];
    int health;
    int treasures;
} Player;

typedef struct {
    char description[200];
    char treasures[100];
    char monster[50];
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark dungeon entrance.");
    strcpy(rooms[0].treasures, "Rusty Sword");
    strcpy(rooms[0].monster, "Goblin");

    strcpy(rooms[1].description, "You find yourself in a candle-lit corridor.");
    strcpy(rooms[1].treasures, "Ancient Scroll");
    strcpy(rooms[1].monster, "Skeleton");

    strcpy(rooms[2].description, "You enter a treasure room filled with gold.");
    strcpy(rooms[2].treasures, "Golden Coin");
    strcpy(rooms[2].monster, "Dragon");

    strcpy(rooms[3].description, "You stumble upon a mysterious altar.");
    strcpy(rooms[3].treasures, "Potion of Healing");
    strcpy(rooms[3].monster, "Vampire");

    strcpy(rooms[4].description, "You see the throne room of the Dungeon Master!");
    strcpy(rooms[4].treasures, "Golden Amulet");
    strcpy(rooms[4].monster, "Dungeon Master");
}

void printPlayerStatus(Player player) {
    printf("\n=== Player Status ===\n");
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Treasures Collected: %d\n", player.treasures);
}

int encounterMonster(Player* player, Room room) {
    printf("A wild %s appears!\n", room.monster);
    
    while (player->health > 0) {
        printf("Do you want to fight or flee? (f/fight, l/flee): ");
        char choice;
        scanf(" %c", &choice);
        
        if (choice == 'f') {
            int damage = rand() % 20 + 5; // random damage
            player->health -= damage;
            printf("You fought bravely but took %d damage!\n", damage);
            if (player->health <= 0) {
                printf("You were defeated by the %s...\n", room.monster);
                return 0;
            }
        } else if (choice == 'l') {
            printf("You fled from the %s!\n", room.monster);
            return 1; // player flees successfully
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void exploreDungeon(Player* player, Room rooms[]) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("\nYou enter: %s\n", rooms[i].description);
        printf("You found: %s\n", rooms[i].treasures);
        
        if (encounterMonster(player, rooms[i]) == 0) {
            break; // player is defeated
        }
        
        player->treasures++;
        printf("You collected the treasure! Total treasures: %d\n", player->treasures);
        
        // Check if player has reached the end
        if (i == NUM_ROOMS - 1 && player->treasures > 0) {
            printf("Congratulations! You found the Golden Amulet!\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Player player;
    strcpy(player.name, "Adventurer");
    player.health = MAX_HEALTH;
    player.treasures = 0;

    Room rooms[NUM_ROOMS];
    initializeRooms(rooms);

    printf("Welcome to the Quest for the Golden Amulet!\n");
    printf("Prepare to explore the treacherous dungeon filled with monsters and treasures!\n");

    while (player.health > 0) {
        printPlayerStatus(player);
        exploreDungeon(&player, rooms);
        if (player.health <= 0) {
            printf("Game Over! Better luck next time, brave Adventurer!\n");
            break;
        }
    }

    return 0;
}