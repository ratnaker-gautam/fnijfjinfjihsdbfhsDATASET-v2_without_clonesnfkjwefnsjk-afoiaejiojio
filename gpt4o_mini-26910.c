//GPT-4o-mini DATASET v1.0 Category: Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_MONSTERS 3

typedef struct {
    char name[20];
    int health;
    int loot;
} Monster;

typedef struct {
    char description[100];
    int item;  // 0: no item, 1: treasure
    Monster monster;
} Room;

typedef struct {
    char name[20];
    int treasure;
} Player;

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].description, "You are in room %d.", i + 1);
        rooms[i].item = rand() % 2; // 50% chance to have treasure
        if (rand() % 2 && i < MAX_MONSTERS) { // 50% chance to have monster
            sprintf(rooms[i].monster.name, "Monster%d", i + 1);
            rooms[i].monster.health = (rand() % 5 + 1) * 10; // Health between 10 to 50
            rooms[i].monster.loot = rand() % 20 + 1; // Loot between 1 to 20
        } else {
            rooms[i].monster.health = 0; // No monster
        }
    }
}

void printRoom(Room room) {
    printf("%s\n", room.description);
    if (room.item) {
        printf("You see a treasure chest here!\n");
    }
    if (room.monster.health > 0) {
        printf("Beware! A %s is here with %d health!\n", room.monster.name, room.monster.health);
    }
}

void battle(Player *player, Room *room) {
    printf("You engage in battle with the %s!\n", room->monster.name);
    while (room->monster.health > 0) {
        int damage = rand() % 10 + 1; // Random damage between 1 to 10
        room->monster.health -= damage;
        printf("You dealt %d damage! %s has %d health left.\n", damage, room->monster.name, room->monster.health);
        if (room->monster.health > 0) {
            printf("The %s attacks you!\n", room->monster.name);
            damage = rand() % 5 + 1; // Random damage between 1 to 5
            printf("You received %d damage!\n", damage);
        }
    }
    printf("You defeated the %s!\n", room->monster.name);
    printf("You loot %d gold from the monster!\n", room->monster.loot);
    player->treasure += room->monster.loot;
    room->monster.health = 0; // Reset monster health
}

void searchRoom(Player *player, Room *room) {
    if (room->item) {
        printf("You found a treasure! You gain 10 gold coins.\n");
        player->treasure += 10;
        room->item = 0; // Mark item as collected
    } else {
        printf("There's nothing else here.\n");
    }
}

int main() {
    srand(time(0));
    Player player = {"Hero", 0};
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    
    int currentRoom = 0;
    char action[20];

    printf("Welcome to the Dungeon Adventure!\n");
    printf("Your goal is to collect as much treasure as possible and defeat monsters!\n");

    while (1) {
        printRoom(rooms[currentRoom]);
        printf("What would you like to do? (search / fight / move / quit): ");
        scanf("%s", action);
        
        if (strcmp(action, "search") == 0) {
            searchRoom(&player, &rooms[currentRoom]);
        } else if (strcmp(action, "fight") == 0) {
            if (rooms[currentRoom].monster.health > 0) {
                battle(&player, &rooms[currentRoom]);
            } else {
                printf("There's no monster to fight!\n");
            }
        } else if (strcmp(action, "move") == 0) {
            currentRoom = (currentRoom + 1) % MAX_ROOMS; // Loop through rooms
            printf("Moving to room %d...\n", currentRoom + 1);
        } else if (strcmp(action, "quit") == 0) {
            printf("You collected %d gold coins. Thanks for playing!\n", player.treasure);
            break;
        } else {
            printf("Invalid action! Please choose again.\n");
        }
    }
    return 0;
}