//GPT-4o-mini DATASET v1.0 Category: Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MONSTERS 5
#define MAX_TREASURES 5
#define MAX_ROOMS 20

typedef struct {
    char name[20];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[20];
    int value;
} Treasure;

typedef struct {
    char name[20];
    Monster monsters[MAX_MONSTERS];
    Treasure treasures[MAX_TREASURES];
} Room;

void initializeMonster(Monster *monster, const char *name, int health, int attack) {
    snprintf(monster->name, sizeof(monster->name), "%s", name);
    monster->health = health;
    monster->attack = attack;
}

void initializeTreasure(Treasure *treasure, const char *name, int value) {
    snprintf(treasure->name, sizeof(treasure->name), "%s", name);
    treasure->value = value;
}

void initializeRoom(Room *room, const char *name) {
    snprintf(room->name, sizeof(room->name), "%s", name);
    for (int i = 0; i < MAX_MONSTERS; i++) {
        initializeMonster(&room->monsters[i], "Monster", rand() % 30 + 1, rand() % 5 + 1);
    }
    for (int i = 0; i < MAX_TREASURES; i++) {
        initializeTreasure(&room->treasures[i], "Treasure", rand() % 100 + 1);
    }
}

void displayRoom(const Room *room) {
    printf("You are in the room: %s\n", room->name);
    printf("Monsters in this room:\n");
    for (int i = 0; i < MAX_MONSTERS; i++) {
        printf("  %s (Health: %d, Attack: %d)\n", room->monsters[i].name, room->monsters[i].health, room->monsters[i].attack);
    }
    printf("Treasures in this room:\n");
    for (int i = 0; i < MAX_TREASURES; i++) {
        printf("  %s (Value: %d)\n", room->treasures[i].name, room->treasures[i].value);
    }
}

int main() {
    srand(time(NULL));

    Room dungeon[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        char roomName[30];
        snprintf(roomName, sizeof(roomName), "Room %d", i + 1);
        initializeRoom(&dungeon[i], roomName);
    }

    int currentRoom = 0;
    int totalValueCollected = 0;
    char command[20];

    printf("Welcome to the Dungeon Crawl Game!\n");

    while (1) {
        displayRoom(&dungeon[currentRoom]);

        printf("Type 'explore' to explore the room, 'next' to go to the next room, or 'exit' to leave: ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            int monsterIndex = rand() % MAX_MONSTERS;
            Monster *monster = &dungeon[currentRoom].monsters[monsterIndex];

            if (monster->health > 0) {
                printf("A wild %s appears!\n", monster->name);
                printf("Do you want to fight? (yes/no): ");
                scanf("%s", command);
                if (strcmp(command, "yes") == 0) {
                    printf("You attack the %s!\n", monster->name);
                    monster->health -= 10; // Assuming the player has a fixed damage.
                    if (monster->health <= 0) {
                        printf("You defeated the %s!\n", monster->name);
                    } else {
                        printf("The %s attacks back!\n", monster->name);
                    }
                }
            } else {
                printf("No monsters left in this room!\n");
            }

        } else if (strcmp(command, "next") == 0) {
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
            } else {
                printf("You have reached the end of the dungeon!\n");
                break;
            }

        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Game.\n");
            break;

        } else {
            printf("Invalid command.\n");
        }

        // Collect treasures
        for (int i = 0; i < MAX_TREASURES; i++) {
            totalValueCollected += dungeon[currentRoom].treasures[i].value;
        }
        printf("You collected treasures worth: %d\n", totalValueCollected);
    }

    printf("Game Over! Total Treasure Value: %d\n", totalValueCollected);
    return 0;
}