//GPT-4o-mini DATASET v1.0 Category: Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_MONSTERS 3

typedef struct {
    char name[20];
    int health;
    int attackDamage;
} Monster;

typedef struct {
    char name[20];
    int value;
} Treasure;

typedef struct {
    char name[20];
    int health;
    int attackDamage;
    Treasure inventory[MAX_INVENTORY];
    int treasureCount;
} Player;

void initializePlayer(Player* player) {
    strcpy(player->name, "Adventurer");
    player->health = 100;
    player->attackDamage = 10;
    player->treasureCount = 0;
}

void initializeMonsters(Monster* monsters) {
    strcpy(monsters[0].name, "Goblin");
    monsters[0].health = 30;
    monsters[0].attackDamage = 5;
    
    strcpy(monsters[1].name, "Troll");
    monsters[1].health = 80;
    monsters[1].attackDamage = 10;

    strcpy(monsters[2].name, "Dragon");
    monsters[2].health = 150;
    monsters[2].attackDamage = 20;
}

void displayWelcomeMessage() {
    printf("Welcome to the Dungeon Adventure Game!\n");
    printf("You have entered a dark and mysterious dungeon.\n");
    printf("Your goal is to find treasures and defeat monsters.\n");
    printf("Good luck, Adventurer!\n");
}

void attack(Player* player, Monster* monster) {
    printf("%s attacks the %s!\n", player->name, monster->name);
    monster->health -= player->attackDamage;

    if (monster->health <= 0) {
        printf("The %s has been defeated!\n", monster->name);
    } else {
        printf("%s has %d health remaining.\n", monster->name, monster->health);
    }
}

void monsterAttack(Player* player, Monster* monster) {
    printf("%s is attacked by the %s!\n", player->name, monster->name);
    player->health -= monster->attackDamage;

    if (player->health <= 0) {
        printf("%s has been defeated!\n", player->name);
    } else {
        printf("%s has %d health remaining.\n", player->name, player->health);
    }
}

void findTreasure(Player* player) {
    if (player->treasureCount < MAX_INVENTORY) {
        static const char* treasureNames[] = {"Gold Coin", "Magic Potion", "Ancient Artifact", "Elven Ring", "Dragon Scale"};
        int treasureValue = rand() % 50 + 1;  // Random value between 1 and 50
        int index = rand() % 5;

        strcpy(player->inventory[player->treasureCount].name, treasureNames[index]);
        player->inventory[player->treasureCount].value = treasureValue;
        player->treasureCount++;

        printf("You found a %s worth %d gold!\n", treasureNames[index], treasureValue);
    } else {
        printf("Your inventory is full! You cannot carry more treasures.\n");
    }
}

void displayInventory(Player* player) {
    if (player->treasureCount == 0) {
        printf("You have no treasures in your inventory.\n");
    } else {
        printf("Your Inventory:\n");
        for (int i = 0; i < player->treasureCount; i++) {
            printf("%d: %s (Value: %d)\n", i + 1, player->inventory[i].name, player->inventory[i].value);
        }
    }
}

int main() {
    srand(time(NULL));
    int choice;
    Player player;
    Monster monsters[MAX_MONSTERS];
    initializePlayer(&player);
    initializeMonsters(monsters);

    displayWelcomeMessage();

    while (player.health > 0) {
        printf("\nWhat would you like to do?\n");
        printf("1. Explore the dungeon\n");
        printf("2. Check inventory\n");
        printf("3. Exit game\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int monsterEncountered = rand() % MAX_MONSTERS;
            Monster* encounteredMonster = &monsters[monsterEncountered];

            printf("You encountered a %s!\n", encounteredMonster->name);
            
            while (player.health > 0 && encounteredMonster->health > 0) {
                printf("1. Attack the %s\n", encounteredMonster->name);
                printf("2. Run away\n");
                printf("Enter your choice: ");
                int actionChoice;
                scanf("%d", &actionChoice);

                if (actionChoice == 1) {
                    attack(&player, encounteredMonster);
                    if (encounteredMonster->health > 0) {
                        monsterAttack(&player, encounteredMonster);
                    }
                } else if (actionChoice == 2) {
                    printf("You ran away from the %s!\n", encounteredMonster->name);
                    break;
                } else {
                    printf("Invalid choice, please try again.\n");
                }
            }

            if (encounteredMonster->health <= 0) {
                findTreasure(&player);
            }
        } else if (choice == 2) {
            displayInventory(&player);
        } else if (choice == 3) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}