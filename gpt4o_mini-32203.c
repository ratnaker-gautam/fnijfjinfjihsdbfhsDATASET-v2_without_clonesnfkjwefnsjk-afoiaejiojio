//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MONSTERS 5
#define MAX_TREASURES 10
#define DUNGEON_SIZE 5

typedef struct {
    int health;
    int attack;
    int position[2]; // x, y coordinates in the dungeon
} Player;

typedef struct {
    int health;
    int attack;
    int position[2];
} Monster;

typedef struct {
    int position[2];
    int value; // Gold or some other value
} Treasure;

void initializePlayer(Player *player) {
    player->health = 100;
    player->attack = 10;
    player->position[0] = 0; // Start at top-left corner
    player->position[1] = 0;
}

void initializeMonsters(Monster *monsters, int count) {
    for (int i = 0; i < count; i++) {
        monsters[i].health = rand() % 50 + 20; // Random health
        monsters[i].attack = rand() % 5 + 5;   // Random attack
        monsters[i].position[0] = rand() % DUNGEON_SIZE;
        monsters[i].position[1] = rand() % DUNGEON_SIZE;
    }
}

void initializeTreasures(Treasure *treasures, int count) {
    for (int i = 0; i < count; i++) {
        treasures[i].position[0] = rand() % DUNGEON_SIZE;
        treasures[i].position[1] = rand() % DUNGEON_SIZE;
        treasures[i].value = rand() % 50 + 10; // Random value
    }
}

void printStatus(Player *player) {
    printf("Player Health: %d\n", player->health);
    printf("Player Position: (%d, %d)\n", player->position[0], player->position[1]);
}

void printMonsters(Monster *monsters, int count) {
    for (int i = 0; i < count; i++) {
        if (monsters[i].health > 0) {
            printf("Monster %d: Health: %d Position: (%d, %d)\n", 
                   i + 1, monsters[i].health, monsters[i].position[0], monsters[i].position[1]);
        }
    }
}

void printTreasures(Treasure *treasures, int count) {
    for (int i = 0; i < count; i++) {
        printf("Treasure %d: Value: %d Position: (%d, %d)\n", 
               i + 1, treasures[i].value, treasures[i].position[0], treasures[i].position[1]);
    }
}

int movePlayer(Player *player, char direction) {
    switch (direction) {
        case 'w': // Up
            if (player->position[0] > 0) player->position[0]--;
            break;
        case 's': // Down
            if (player->position[0] < DUNGEON_SIZE - 1) player->position[0]++;
            break;
        case 'a': // Left
            if (player->position[1] > 0) player->position[1]--;
            break;
        case 'd': // Right
            if (player->position[1] < DUNGEON_SIZE - 1) player->position[1]++;
            break;
        default:
            printf("Invalid move!\n");
            return 0;
    }
    return 1;
}

void encounterMonster(Player *player, Monster *monster) {
    printf("You've encountered a monster!\n");
    while (player->health > 0 && monster->health > 0) {
        monster->health -= player->attack;
        printf("You attacked the monster! Monster's health: %d\n", monster->health);
        if (monster->health <= 0) {
            printf("You've defeated the monster!\n");
            return;
        }
        player->health -= monster->attack;
        printf("The monster attacked you! Your health: %d\n", player->health);
    }
    if (player->health <= 0) {
        printf("You have been defeated!\n");
    }
}

void collectTreasure(Player *player, Treasure *treasure) {
    printf("You collected a treasure worth %d gold!\n", treasure->value);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Player player;
    Monster monsters[MAX_MONSTERS];
    Treasure treasures[MAX_TREASURES];
    initializePlayer(&player);
    initializeMonsters(monsters, MAX_MONSTERS);
    initializeTreasures(treasures, MAX_TREASURES);

    char command;
    while (player.health > 0) {
        printStatus(&player);
        printMonsters(monsters, MAX_MONSTERS);
        printTreasures(treasures, MAX_TREASURES);
        
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &command);
        
        if (movePlayer(&player, command)) {
            for (int i = 0; i < MAX_MONSTERS; i++) {
                if (player.position[0] == monsters[i].position[0] && 
                    player.position[1] == monsters[i].position[1] &&
                    monsters[i].health > 0) {
                    encounterMonster(&player, &monsters[i]);
                }
            }
            for (int j = 0; j < MAX_TREASURES; j++) {
                if (player.position[0] == treasures[j].position[0] &&
                    player.position[1] == treasures[j].position[1]) {
                    collectTreasure(&player, &treasures[j]);
                }
            }
        }
    }
    return 0;
}