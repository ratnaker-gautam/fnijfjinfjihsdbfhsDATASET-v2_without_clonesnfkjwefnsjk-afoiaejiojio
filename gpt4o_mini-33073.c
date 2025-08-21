//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5

typedef struct {
    char *description;
    int hasMonster;
} Room;

typedef struct {
    char *name;
    int health;
} Player;

void initializeRooms(Room rooms[]);
void printRoomDescription(Room room);
void encounterMonster(Player *player, Room room);
void exploreHouse(Player *player, Room rooms[]);
void displayPlayerStatus(Player player);

int main() {
    Room rooms[MAX_ROOMS];
    Player player;

    player.name = "Ghost Hunter";
    player.health = 100;

    initializeRooms(rooms);
    exploreHouse(&player, rooms);

    return 0;
}

void initializeRooms(Room rooms[]) {
    rooms[0].description = "You are in a dimly lit hallway, cobwebs in every corner.";
    rooms[0].hasMonster = 1; // Monster present
    rooms[1].description = "A dusty old room with a creaky floor.";
    rooms[1].hasMonster = 0; // No monster
    rooms[2].description = "The kitchen, filled with rotten food.";
    rooms[2].hasMonster = 1; // Monster present
    rooms[3].description = "A grand bathroom, the mirror is cracked.";
    rooms[3].hasMonster = 0; // No monster
    rooms[4].description = "A cellar with shelves filled with jars of strange substances.";
    rooms[4].hasMonster = 1; // Monster present
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
}

void encounterMonster(Player *player, Room room) {
    printf("Oh no! You encountered a monster in this room!\n");
    int damage = rand() % 50;  // Random damage between 0 and 50
    player->health -= damage;
    printf("You've been attacked! You lost %d health.\n", damage);
    printf("Your current health: %d\n", player->health);
    
    if (player->health <= 0) {
        printf("You have succumbed to your injuries! Game Over.\n");
        exit(0);
    }
}

void exploreHouse(Player *player, Room rooms[]) {
    srand(time(NULL));
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Entering Room %d:\n", i + 1);
        printRoomDescription(rooms[i]);
        
        if (rooms[i].hasMonster) {
            encounterMonster(player, rooms[i]);
        }

        displayPlayerStatus(*player);
        printf("\nPress Enter to continue exploring...\n");
        getchar();
    }

    printf("Congratulations! You have explored the haunted house and survived!\n");
}

void displayPlayerStatus(Player player) {
    printf("%s's current health: %d\n", player.name, player.health);
}