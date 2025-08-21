//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_MONSTERS 3

typedef struct {
    char name[20];
    int health;
} Monster;

typedef struct {
    char name[20];
    int power;
} Item;

typedef struct {
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];
    int monster_count;
    int item_count;
} Game;

void initialize(Game *game) {
    game->monster_count = 0;
    game->item_count = 0;
}

void add_monster(Game *game, const char *name, int health) {
    if (game->monster_count < MAX_MONSTERS) {
        strcpy(game->monsters[game->monster_count].name, name);
        game->monsters[game->monster_count].health = health;
        game->monster_count++;
    }
}

void add_item(Game *game, const char *name, int power) {
    if (game->item_count < MAX_ITEMS) {
        strcpy(game->items[game->item_count].name, name);
        game->items[game->item_count].power = power;
        game->item_count++;
    }
}

void display_intro() {
    printf("Welcome to the Dungeon Adventure!\n");
    printf("You are about to enter a dark dungeon filled with monsters and treasures.\n\n");
}

void display_monsters(Game *game) {
    printf("Monsters in the dungeon:\n");
    for (int i = 0; i < game->monster_count; i++) {
        printf("- %s (Health: %d)\n", game->monsters[i].name, game->monsters[i].health);
    }
    printf("\n");
}

void display_items(Game *game) {
    printf("Items available in the dungeon:\n");
    for (int i = 0; i < game->item_count; i++) {
        printf("- %s (Power: %d)\n", game->items[i].name, game->items[i].power);
    }
    printf("\n");
}

void battle(Monster *monster) {
    printf("You encountered a %s!\n", monster->name);
    while (monster->health > 0) {
        printf("You attack the %s!\n", monster->name);
        int damage = rand() % 10 + 1;
        monster->health -= damage;
        printf("You dealt %d damage! %s's remaining health: %d\n", damage, monster->name, monster->health);

        if (monster->health > 0) {
            damage = rand() % 5 + 1;
            printf("The %s attacks you!\n", monster->name);
            printf("You take %d damage!\n", damage);
            // Add player health deduction logic if needed
        }

        // Check conditions and allow exit, retry, or flee
    }
    printf("You defeated the %s!\n\n", monster->name);
}

int main() {
    srand(time(0));
    Game game;
    initialize(&game);

    display_intro();

    add_monster(&game, "Goblin", 20);
    add_monster(&game, "Orc", 25);
    add_monster(&game, "Dragon", 50);
    
    add_item(&game, "Sword", 10);
    add_item(&game, "Shield", 5);
    
    display_monsters(&game);
    display_items(&game);

    char choice[20];
    while (1) {
        printf("What would you like to do? (fight, items, exit): ");
        scanf("%s", choice);

        if (strcmp(choice, "fight") == 0) {
            int monster_index = rand() % game.monster_count;
            battle(&game.monsters[monster_index]);
        } else if (strcmp(choice, "items") == 0) {
            display_items(&game);
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}