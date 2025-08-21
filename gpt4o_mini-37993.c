//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_MONSTERS 5

typedef struct {
    char name[20];
    int health;
    int damage;
} Monster;

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
    Monster monsters[MAX_MONSTERS];
    int monsterCount;
} Dungeon;

void initDungeon(Dungeon *dungeon) {
    // Initialize Dungeon Items
    strcpy(dungeon->items[0].name, "Gold Coin");
    dungeon->items[0].value = 10;

    strcpy(dungeon->items[1].name, "Health Potion");
    dungeon->items[1].value = 20;

    dungeon->itemCount = 2;

    // Initialize Monsters
    strcpy(dungeon->monsters[0].name, "Goblin");
    dungeon->monsters[0].health = 30;
    dungeon->monsters[0].damage = 5;

    strcpy(dungeon->monsters[1].name, "Orc");
    dungeon->monsters[1].health = 50;
    dungeon->monsters[1].damage = 10;

    dungeon->monsterCount = 2;
}

void displayItems(Dungeon *dungeon) {
    printf("Items in the Dungeon:\n");
    for (int i = 0; i < dungeon->itemCount; i++) {
        printf(" - %s: %d gold\n", dungeon->items[i].name, dungeon->items[i].value);
    }
}

void displayMonsters(Dungeon *dungeon) {
    printf("Monsters in the Dungeon:\n");
    for (int i = 0; i < dungeon->monsterCount; i++) {
        printf(" - %s: %d HP, %d Damage\n", dungeon->monsters[i].name,
               dungeon->monsters[i].health, dungeon->monsters[i].damage);
    }
}

void playerEncounter(Dungeon *dungeon) {
    srand(time(NULL));
    int monsterIndex = rand() % dungeon->monsterCount;
    Monster encountered = dungeon->monsters[monsterIndex];

    printf("You have encountered a %s!\n", encountered.name);

    while (encountered.health > 0) {
        printf("You fight the %s!\n", encountered.name);
        encountered.health -= 10; // simple player attack
        printf("You dealt 10 damage. %s has %d HP left.\n", encountered.name, encountered.health);
        
        if (encountered.health > 0) {
            printf("The %s attacks you!\n", encountered.name);
            printf("You lose %d health.\n", encountered.damage);
        }
    }

    printf("You have defeated the %s!\n", encountered.name);
}

void findTreasure(Dungeon *dungeon) {
    int treasureIndex = rand() % dungeon->itemCount;
    Item foundItem = dungeon->items[treasureIndex];
    printf("You found a %s worth %d gold!\n", foundItem.name, foundItem.value);
}

int main() {
    Dungeon dungeon;
    initDungeon(&dungeon);
    char command[20];

    printf("Welcome to the Dungeon Explorer!\n");
    printf("Type 'explore' to explore the dungeon or 'exit' to leave.\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "explore") == 0) {
            int encounterType = rand() % 2;
            if (encounterType == 0) {
                playerEncounter(&dungeon);
            } else {
                findTreasure(&dungeon);
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Leaving the dungeon. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Try 'explore' or 'exit'.\n");
        }
    }

    return 0;
}