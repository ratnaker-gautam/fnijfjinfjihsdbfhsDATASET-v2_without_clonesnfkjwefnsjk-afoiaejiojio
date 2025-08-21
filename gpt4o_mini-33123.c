//GPT-4o-mini DATASET v1.0 Category: Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define DUNGEON_SIZE 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int damage;
} Character;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int value;
} Item;

typedef struct {
    Character monster;
    Item treasure;
} Room;

Room dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
Character player;
int playerGold = 0;

void initDungeon() {
    const char *monsterNames[] = {"Goblin", "Skeleton", "Orc", "Zombie"};
    const char *treasureNames[] = {"Gold Coin", "Magic Potion", "Ancient Scroll"};
    
    for(int i = 0; i < DUNGEON_SIZE; i++) {
        for(int j = 0; j < DUNGEON_SIZE; j++) {
            // Randomize monster
            if (rand() % 2) {
                strcpy(dungeon[i][j].monster.name, monsterNames[rand() % 4]);
                dungeon[i][j].monster.health = (rand() % 21) + 10; // 10 to 30 health
                dungeon[i][j].monster.damage = (rand() % 6) + 5;  // 5 to 10 damage
            } else {
                dungeon[i][j].monster.health = 0; // No monster
            }
            // Randomize treasure
            if (rand() % 2) {
                strcpy(dungeon[i][j].treasure.name, treasureNames[rand() % 3]);
                dungeon[i][j].treasure.value = (rand() % 10) + 1; // Treasure worth 1 to 10
            } else {
                dungeon[i][j].treasure.value = 0; // No treasure
            }
        }
    }
}

void printStatus() {
    printf("Player: %s | Health: %d | Gold: %d\n", player.name, player.health, playerGold);
}

void definePlayer() {
    printf("Enter your character name: ");
    fgets(player.name, MAX_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline
    player.health = 100; // Starting health
}

void fightMonster(Character *monster) {
    printf("You encounter a %s!\n", monster->name);
    
    while (monster->health > 0 && player.health > 0) {
        // Player attacks
        printf("You attack %s for %d damage!\n", monster->name, 10);
        monster->health -= 10;

        // Monster attacks
        if (monster->health > 0) {
            printf("%s attacks you for %d damage!\n", monster->name, monster->damage);
            player.health -= monster->damage;
        }

        printf("You have %d health left.\n", player.health);
        printf("%s has %d health left.\n", monster->name, monster->health);
    }

    if (player.health <= 0) {
        printf("You have been defeated!\n");
        exit(0);
    } else {
        printf("You have defeated the %s!\n", monster->name);
        playerGold += 5; // Reward for defeating the monster
    }
}

void collectTreasure(Item treasure) {
    printf("You found a %s worth %d gold!\n", treasure.name, treasure.value);
    playerGold += treasure.value;
}

void exploreDungeon() {
    int x = 0, y = 0;
    char command[10];

    while (1) {
        printStatus();
        printf("You are in room (%d, %d).\n", x, y);

        if (dungeon[x][y].monster.health > 0) {
            fightMonster(&dungeon[x][y].monster);
        }

        if (dungeon[x][y].treasure.value > 0) {
            collectTreasure(dungeon[x][y].treasure);
            dungeon[x][y].treasure.value = 0; // Treasure can only be collected once
        }

        printf("Enter command (north, south, east, west or quit): ");
        scanf("%s", command);

        if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else if (strcmp(command, "north") == 0 && x > 0) {
            x--;
        } else if (strcmp(command, "south") == 0 && x < DUNGEON_SIZE - 1) {
            x++;
        } else if (strcmp(command, "east") == 0 && y < DUNGEON_SIZE - 1) {
            y++;
        } else if (strcmp(command, "west") == 0 && y > 0) {
            y--;
        } else {
            printf("You can't move in that direction!\n");
        }
    }
}

int main() {
    srand(time(NULL));
    definePlayer();
    initDungeon();
    exploreDungeon();
    return 0;
}