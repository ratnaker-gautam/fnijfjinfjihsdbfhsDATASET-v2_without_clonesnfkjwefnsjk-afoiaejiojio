//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MONSTERS 5
#define MAX_ITEMS 10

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
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];
    int numMonsters;
    int numItems;
    int playerHealth;
} GameState;

void setupGame(GameState *game) {
    // Set up monsters
    game->numMonsters = 3;
    snprintf(game->monsters[0].name, sizeof(game->monsters[0].name), "Goblin");
    game->monsters[0].health = 10;
    game->monsters[0].damage = 2;

    snprintf(game->monsters[1].name, sizeof(game->monsters[1].name), "Orc");
    game->monsters[1].health = 15;
    game->monsters[1].damage = 3;

    snprintf(game->monsters[2].name, sizeof(game->monsters[2].name), "Troll");
    game->monsters[2].health = 20;
    game->monsters[2].damage = 4;

    // Set up items
    game->numItems = 3;
    snprintf(game->items[0].name, sizeof(game->items[0].name), "Health Potion");
    game->items[0].value = 10;

    snprintf(game->items[1].name, sizeof(game->items[1].name), "Gold Coin");
    game->items[1].value = 5;

    snprintf(game->items[2].name, sizeof(game->items[2].name), "Treasure Map");
    game->items[2].value = 50;

    // Initialize player health
    game->playerHealth = 30;
}

void displayStatus(GameState *game) {
    printf("Player Health: %d\n", game->playerHealth);
    printf("Monsters remaining:\n");
    for (int i = 0; i < game->numMonsters; i++) {
        printf("  %s: %d HP\n", game->monsters[i].name, game->monsters[i].health);
    }
    printf("Items in Dungeon:\n");
    for (int i = 0; i < game->numItems; i++) {
        printf("  %s (Value: %d)\n", game->items[i].name, game->items[i].value);
    }
}

int attackMonster(GameState *game, int monsterIndex) {
    game->monsters[monsterIndex].health -= 5; // Player attack
    if (game->monsters[monsterIndex].health <= 0) {
        printf("You defeated the %s!\n", game->monsters[monsterIndex].name);
        return 1; // Monster is dead
    }
    return 0; // Monster is still alive
}

void monsterAttack(GameState *game, int monsterIndex) {
    game->playerHealth -= game->monsters[monsterIndex].damage;
    printf("The %s attacks you! You lose %d health.\n", game->monsters[monsterIndex].name, game->monsters[monsterIndex].damage);
}

void playGame(GameState *game) {
    int monsterIndex, action;
    while (game->playerHealth > 0 && game->numMonsters > 0) {
        displayStatus(game);
        printf("Choose an action:\n1. Attack Monster\n2. Heal\n3. Flee\n");
        scanf("%d", &action);

        if (action == 1) {
            printf("Choose a monster to attack (0-%d): ", game->numMonsters - 1);
            scanf("%d", &monsterIndex);
            if (monsterIndex >= 0 && monsterIndex < game->numMonsters) {
                if (attackMonster(game, monsterIndex)) {
                    for (int i = monsterIndex; i < game->numMonsters - 1; i++) {
                        game->monsters[i] = game->monsters[i + 1]; // Shift left
                    }
                    game->numMonsters--;
                }
                monsterAttack(game, monsterIndex);
            } else {
                printf("Invalid monster index!\n");
            }
        } else if (action == 2) {
            game->playerHealth += game->items[0].value;
            printf("You heal yourself for %d health.\n", game->items[0].value);
        } else if (action == 3) {
            printf("You fled the battle!\n");
            break;
        } else {
            printf("Invalid action!\n");
        }
    }

    if (game->playerHealth <= 0) {
        printf("You have been defeated!\n");
    } else if (game->numMonsters <= 0) {
        printf("You defeated all the monsters! You win!\n");
    }
}

int main() {
    srand(time(NULL));

    GameState game;
    setupGame(&game);
    playGame(&game);

    return 0;
}