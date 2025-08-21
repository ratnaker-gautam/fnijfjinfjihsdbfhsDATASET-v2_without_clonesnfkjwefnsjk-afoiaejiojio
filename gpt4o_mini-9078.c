//GPT-4o-mini DATASET v1.0 Category: Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MONSTERS 5
#define MAX_ITEMS 5
#define NAME_LENGTH 30
#define DESC_LENGTH 100

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
    int defense;
} Monster;

typedef struct {
    char name[NAME_LENGTH];
    char description[DESC_LENGTH];
} Item;

typedef struct {
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];
    int monsterCount;
    int itemCount;
} Dungeon;

void initDungeon(Dungeon *dungeon) {
    strcpy(dungeon->monsters[0].name, "Goblin");
    dungeon->monsters[0].health = 30;
    dungeon->monsters[0].attack = 5;
    dungeon->monsters[0].defense = 1;

    strcpy(dungeon->monsters[1].name, "Skeleton");
    dungeon->monsters[1].health = 25;
    dungeon->monsters[1].attack = 4;
    dungeon->monsters[1].defense = 2;

    strcpy(dungeon->monsters[2].name, "Orc");
    dungeon->monsters[2].health = 50;
    dungeon->monsters[2].attack = 7;
    dungeon->monsters[2].defense = 3;

    strcpy(dungeon->monsters[3].name, "Troll");
    dungeon->monsters[3].health = 70;
    dungeon->monsters[3].attack = 10;
    dungeon->monsters[3].defense = 5;

    strcpy(dungeon->monsters[4].name, "Dragon");
    dungeon->monsters[4].health = 100;
    dungeon->monsters[4].attack = 15;
    dungeon->monsters[4].defense = 8;

    dungeon->monsterCount = 5;

    strcpy(dungeon->items[0].name, "Health Potion");
    strcpy(dungeon->items[0].description, "Restores 20 health.");

    strcpy(dungeon->items[1].name, "Sword");
    strcpy(dungeon->items[1].description, "Increases attack by 3.");

    strcpy(dungeon->items[2].name, "Shield");
    strcpy(dungeon->items[2].description, "Increases defense by 2.");

    strcpy(dungeon->items[3].name, "Magic Amulet");
    strcpy(dungeon->items[3].description, "Increases health by 10.");

    strcpy(dungeon->items[4].name, "Treasure Chest");
    strcpy(dungeon->items[4].description, "A chest full of gold!");

    dungeon->itemCount = 5;
}

void battle(Monster *monster) {
    int playerHealth = 100;
    int playerAttack = 10;
    while (monster->health > 0 && playerHealth > 0) {
        // Player attack
        int damage = playerAttack - monster->defense;
        if (damage < 0) damage = 0;
        monster->health -= damage;
        printf("You attack the %s for %d damage! (Monster HP: %d)\n", 
                monster->name, damage, monster->health);
        
        // Monster attack
        damage = monster->attack; // Assuming no defense for the player
        playerHealth -= damage;
        printf("The %s attacks you for %d damage! (Your HP: %d)\n", 
                monster->name, damage, playerHealth);
    }

    if (playerHealth <= 0) {
        printf("You were defeated by the %s!\n", monster->name);
        exit(0);
    } else {
        printf("You defeated the %s!\n", monster->name);
    }
}

void exploreDungeon(Dungeon *dungeon) {
    srand(time(NULL));
    int action;
    int monsterIndex;

    while (1) {
        printf("\nWhat would you like to do?\n1. Explore\n2. Check items\n3. Escape\n");
        scanf("%d", &action);

        if (action == 1) {
            monsterIndex = rand() % dungeon->monsterCount;
            printf("A wild %s appears!\n", dungeon->monsters[monsterIndex].name);
            battle(&dungeon->monsters[monsterIndex]);
        } else if (action == 2) {
            printf("Your items:\n");
            for (int i = 0; i < dungeon->itemCount; i++) {
                printf("%d. %s - %s\n", i + 1, dungeon->items[i].name, dungeon->items[i].description);
            }
        } else if (action == 3) {
            printf("You successfully escaped the dungeon! Congratulations!\n");
            break;
        } else {
            printf("Invalid action! Please choose again.\n");
        }
    }
}

int main() {
    Dungeon dungeon;
    initDungeon(&dungeon);
    
    printf("Welcome to the Dungeon Explorer!\n");
    exploreDungeon(&dungeon);
    
    return 0;
}