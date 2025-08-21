//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 50

typedef struct {
    char description[200];
    char monster[50];
    int hasTreasure;
} Room;

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int treasureCount;
} Player;

Room createRoom(const char* description, const char* monster, int hasTreasure) {
    Room room;
    strncpy(room.description, description, sizeof(room.description));
    strncpy(room.monster, monster, sizeof(room.monster));
    room.hasTreasure = hasTreasure;
    return room;
}

void displayRoom(const Room* room) {
    printf("\nYou enter a room: %s\n", room->description);
    if (strlen(room->monster) > 0) {
        printf("A wild %s appears!\n", room->monster);
    }
    if (room->hasTreasure) {
        printf("You find a treasure chest in the corner!\n");
    }
}

void fightMonster(Player* player, const char* monster) {
    printf("You engage in battle with the %s!\n", monster);
    srand(time(NULL));
    int monsterHealth = rand() % 30 + 20; // Monster health between 20 and 49
    while (player->health > 0 && monsterHealth > 0) {
        monsterHealth -= rand() % 10 + 5; // Player attacks
        printf("You hit the %s! It has %d health left.\n", monster, monsterHealth);
        if (monsterHealth > 0) {
            player->health -= rand() % 5 + 3; // Monster attacks
            printf("The %s attacks back! You have %d health left.\n", monster, player->health);
        }
    }
    if (monsterHealth <= 0) {
        printf("You defeated the %s!\n", monster);
    } else {
        printf("You were defeated by the %s...\n", monster);
    }
}

void collectTreasure(Player* player) {
    printf("You collect the treasure!\n");
    player->treasureCount++;
    printf("You now have %d treasures.\n", player->treasureCount);
}

int main() {
    Room rooms[MAX_ROOMS];
    Player player;
    player.health = 100;
    player.treasureCount = 0;

    // Initialize rooms
    rooms[0] = createRoom("a dark and eerie chamber", "Ghost", 1);
    rooms[1] = createRoom("a room filled with strange machinery", "Android", 0);
    rooms[2] = createRoom("a corridor lined with glowing symbols", "Vampire", 1);
    rooms[3] = createRoom("an ancient library", "", 0);
    rooms[4] = createRoom("an abandoned laboratory", "Zombie", 1);
    rooms[5] = createRoom("a room full of mirrors", "", 0);
    rooms[6] = createRoom("a chilling ice room", "Ice Spirit", 1);
    rooms[7] = createRoom("an ominous chamber with fog", "Demon", 0);
    rooms[8] = createRoom("a high-tech control room", "", 1);
    rooms[9] = createRoom("the exit, bathed in light", "", 0);

    printf("Welcome to the Futuristic Haunted House Simulator!\n");
    printf("Prepare yourself for an adventure!\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        displayRoom(&rooms[i]);

        if (strlen(rooms[i].monster) > 0) {
            fightMonster(&player, rooms[i].monster);
            if (player.health <= 0) {
                break; // Player lost
            }
        }

        if (rooms[i].hasTreasure) {
            collectTreasure(&player);
        }

        printf("Current Health: %d\n", player.health);
        if (player.health <= 0) {
            printf("You have succumbed to the horrors of the haunted house!\n");
            break;
        }

        // Pause to simulate exploring
        sleep(2);
    }

    if (player.health > 0) {
        printf("Congratulations! You've made it through the haunted house with %d treasures!\n", player.treasureCount);
    }

    return 0;
}