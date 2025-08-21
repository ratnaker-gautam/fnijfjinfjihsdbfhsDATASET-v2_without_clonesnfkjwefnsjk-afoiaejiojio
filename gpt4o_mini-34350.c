//GPT-4o-mini DATASET v1.0 Category: Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 5
#define MONSTER_ENCOUNTER_CHANCE 30 // 30% chance to encounter a monster
#define MAX_HEALTH 100

typedef struct Player {
    int health;
    int treasures;
} Player;

typedef struct Room {
    char *description;
    int treasure;
    int monster; // Represents monster presence (0: no monster, 1: monster present)
} Room;

void initializeRooms(Room *rooms) {
    rooms[0] = (Room){"You are in a gloomy room. You see a treasure chest in the corner.", 10, 0};
    rooms[1] = (Room){"You enter a dark corridor. There seems to be something lurking here...", 0, 1};
    rooms[2] = (Room){"This room is filled with cobwebs and you feel a chill. There is treasure here!", 20, 0};
    rooms[3] = (Room){"You find yourself in front of a raging river. You must find a way to cross!", 0, 1};
    rooms[4] = (Room){"You can hear the echoes of your footsteps. A treasure lies on the pedestal before you.", 15, 0};
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
    if (room.treasure > 0) {
        printf("You found %d gold coins!\n", room.treasure);
    }
}

void battleMonster(Player *player) {
    printf("A monster appears! You have to fight!\n");
    int outcome = rand() % 2; // Random outcome of 0 (lose) or 1 (win)
    if (outcome == 0) {
        int damage = rand() % 20 + 1;
        player->health -= damage;
        printf("You were defeated by the monster and lost %d health! Your health is now %d.\n", damage, player->health);
    } else {
        printf("You courageously fought and defeated the monster!\n");
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    Player player = {MAX_HEALTH, 0};
    Room rooms[ROOM_COUNT];
    initializeRooms(rooms);

    printf("Welcome to the Dungeon Adventure Game!\n");
    printf("You start with %d health and %d treasures.\n", player.health, player.treasures);
    
    for (int i = 0; i < ROOM_COUNT; i++) {
        printf("\n--- You enter Room %d ---\n", i + 1);
        printRoomDescription(rooms[i]);

        // Check for treasure
        if (rooms[i].treasure > 0) {
            player.treasures += rooms[i].treasure;
            rooms[i].treasure = 0; // Empty the treasure after collecting
        }

        // Check for monster
        if (rooms[i].monster && (rand() % 100) < MONSTER_ENCOUNTER_CHANCE) {
            battleMonster(&player);
            if (player.health <= 0) {
                printf("You have fallen in battle... Game Over.\n");
                return 0;
            }
        }

        printf("Your current health: %d\n", player.health);
        printf("Total treasures collected: %d\n", player.treasures);
    }

    printf("\nCongratulations! You've explored the dungeon and collected a total of %d treasures!\n", player.treasures);
    return 0;
}