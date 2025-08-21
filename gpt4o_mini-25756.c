//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ENEMIES 5
#define MAX_ITEMS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Character;

typedef struct {
    char name[NAME_LENGTH];
    int healthBoost;
    int attackBoost;
} Item;

void printWelcome();
void createCharacter(Character *player);
void createEnemies(Character enemies[], int *enemyCount);
void displayStatus(Character *player, Character enemies[], int enemyCount);
void battle(Character *player, Character *enemy);
void useItem(Character *player, Item items[], int itemCount);
void listItems(Item items[], int itemCount);
void gameLoop();

int main() {
    srand(time(NULL));
    printWelcome();
    gameLoop();
    return 0;
}

void printWelcome() {
    printf("*********************************\n");
    printf("*      WELCOME TO BATTLE QUEST   *\n");
    printf("*********************************\n");
}

void createCharacter(Character *player) {
    printf("Enter your character's name: ");
    fgets(player->name, NAME_LENGTH, stdin);
    player->name[strcspn(player->name, "\n")] = 0;  // Remove trailing newline
    player->health = 100;
    player->attack = 10;
}

void createEnemies(Character enemies[], int *enemyCount) {
    char *names[] = {"Goblin", "Orc", "Troll", "Vampire", "Zombie"};
    *enemyCount = rand() % MAX_ENEMIES + 1; // Random number of enemies (1 to 5)

    for (int i = 0; i < *enemyCount; i++) {
        strcpy(enemies[i].name, names[rand() % 5]);
        enemies[i].health = (rand() % 50 + 50); // Enemies have health between 50 and 100
        enemies[i].attack = (rand() % 5 + 5); // Enemies attack power between 5 and 10
    }
}

void displayStatus(Character *player, Character enemies[], int enemyCount) {
    printf("\nYour Character: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Attack: %d\n\n", player->attack);

    printf("Enemies:\n");
    for (int i = 0; i < enemyCount; i++) {
        printf("%s - Health: %d, Attack: %d\n", enemies[i].name, enemies[i].health, enemies[i].attack);
    }
}

void battle(Character *player, Character *enemy) {
    printf("\nYou are battling %s!\n", enemy->name);
    while (player->health > 0 && enemy->health > 0) {
        printf("You attack %s for %d damage!\n", enemy->name, player->attack);
        enemy->health -= player->attack;
        
        if (enemy->health <= 0) {
            printf("%s has been defeated!\n", enemy->name);
            break;
        }

        printf("%s attacks you for %d damage!\n", enemy->name, enemy->attack);
        player->health -= enemy->attack;

        if (player->health <= 0) {
            printf("You have been defeated by %s!\n", enemy->name);
            break;
        }

        printf("Your Health: %d, %s's Health: %d\n", player->health, enemy->name, enemy->health);
        sleep(1);
    }
}

void useItem(Character *player, Item items[], int itemCount) {
    printf("\nSelect an item to use:\n");
    listItems(items, itemCount);
    int choice;
    scanf("%d", &choice);
    getchar(); // Consume newline

    if (choice < 1 || choice > itemCount) {
        printf("Invalid choice.\n");
    } else {
        player->health += items[choice - 1].healthBoost;
        player->attack += items[choice - 1].attackBoost;
        printf("You used %s! Health: %d, Attack: %d\n", items[choice - 1].name, player->health, player->attack);
    }
}

void listItems(Item items[], int itemCount) {
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s (Health Boost: +%d, Attack Boost: +%d)\n", i + 1, items[i].name, items[i].healthBoost, items[i].attackBoost);
    }
}

void gameLoop() {
    Character player;
    createCharacter(&player);
    
    Character enemies[MAX_ENEMIES];
    int enemyCount = 0;

    Item items[MAX_ITEMS] = {
        {"Health Potion", 20, 0},
        {"Strength Elixir", 0, 5},
        {"Mega Potion", 50, 0},
        {"Berserk Potion", 0, 15},
        {"Revive Potion", 0, 0}
    };
    
    while (player.health > 0) {
        createEnemies(enemies, &enemyCount);
        displayStatus(&player, enemies, enemyCount);
        
        for (int i = 0; i < enemyCount; i++) {
            battle(&player, &enemies[i]);
            if (player.health <= 0) {
                break;
            }
        }

        if (player.health > 0) {
            printf("You have defeated all enemies!\n");
            useItem(&player, items, 5);
        }
    }
    printf("Game Over! Thanks for playing!\n");
}