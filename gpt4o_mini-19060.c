//GPT-4o-mini DATASET v1.0 Category: Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Character;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int healAmount;
} Item;

void initializeCharacter(Character *character) {
    strcpy(character->name, "Adventurer");
    character->health = 100;
    character->attack = 10;
}

void initializeItems(Item items[]) {
    strcpy(items[0].name, "Health Potion");
    items[0].healAmount = 20;

    strcpy(items[1].name, "Mega Health Potion");
    items[1].healAmount = 50;

    strcpy(items[2].name, "Elixir of Strength");
    items[2].healAmount = 0; // This item is not for health, may affect strength

    strcpy(items[3].name, "Minor Health Potion");
    items[3].healAmount = 10;

    strcpy(items[4].name, "Strength Potion");
    items[4].healAmount = 0; // Another stat item
}

void displayEncounter(Character *character) {
    printf("\nYou encounter a wild monster!\n");
    printf("Monster attacks! You lose %d health.\n", (rand() % 20) + 1);
}

void displayItems(Item items[], int itemCount) {
    printf("\nAvailable items:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s (Heals %d HP)\n", i + 1, items[i].name, items[i].healAmount);
    }
}

void useItem(Character *character, Item items[], int choice) {
    if (choice < 1 || choice > MAX_ITEMS) {
        printf("Invalid choice!\n");
        return;
    }
    character->health += items[choice - 1].healAmount;
    printf("You used %s! Your health is now %d.\n", items[choice - 1].name, character->health);
}

int main() {
    srand(time(NULL));

    Character player;
    Item items[MAX_ITEMS];
    int enterDungeon = 1;

    initializeCharacter(&player);
    initializeItems(items);

    printf("Welcome to the Dungeon Adventure!\n\n");

    while (player.health > 0 && enterDungeon) {
        printf("You have %d health remaining.\n", player.health);
        printf("1. Explore the dungeon\n2. Check your items\n3. Exit game\n");
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayEncounter(&player);
                player.health -= (rand() % 20) + 10; // Random damage to the player
                if (player.health <= 0) {
                    printf("You have been defeated!\n");
                }
                break;

            case 2:
                displayItems(items, MAX_ITEMS);
                printf("Which item would you like to use? (1-5): ");
                int itemChoice;
                scanf("%d", &itemChoice);
                useItem(&player, items, itemChoice);
                break;

            case 3:
                printf("Thank you for playing!\n");
                enterDungeon = 0;
                break;

            default:
                printf("Please choose a valid option.\n");
        }
    }

    if (player.health <= 0) {
        printf("You succumb to your wounds. Game Over.\n");
    }

    return 0;
}