//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_MONSTERS 3
#define MAX_ITEMS 3

typedef struct {
    char name[50];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[50];
    int power;
} Item;

typedef struct {
    char name[50];
    int health;
    Item inventory[MAX_INVENTORY];
    int num_items;
} Player;

void initialize_monsters(Monster monsters[]) {
    strcpy(monsters[0].name, "Goblin");
    monsters[0].health = 30;
    monsters[0].attack = 10;

    strcpy(monsters[1].name, "Orc");
    monsters[1].health = 50;
    monsters[1].attack = 15;

    strcpy(monsters[2].name, "Dragon");
    monsters[2].health = 100;
    monsters[2].attack = 25;
}

void initialize_items(Item items[]) {
    strcpy(items[0].name, "Healing Potion");
    items[0].power = 20;

    strcpy(items[1].name, "Magic Sword");
    items[1].power = 15;

    strcpy(items[2].name, "Shield");
    items[2].power = 5;
}

void print_player_status(Player player) {
    printf("Player: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Inventory: ");
    for(int i = 0; i < player.num_items; i++) {
        printf("%s ", player.inventory[i].name);
    }
    printf("\n");
}

int battle(Player *player, Monster *monster) {
    printf("You encountered a %s!\n", monster->name);
    while(player->health > 0 && monster->health > 0) {
        monster->health -= player->health < 0 ? 0 : 10; // Player attacks
        printf("You attack %s. Monster health: %d\n", monster->name, monster->health);

        if(monster->health > 0) {
            player->health -= monster->attack; // Monster attacks
            printf("%s attacks you! Your health: %d\n", monster->name, player->health);
        }
    }
    if(player->health <= 0) {
        printf("You were defeated by the %s...\n", monster->name);
        return 0;
    }
    printf("You defeated the %s!\n", monster->name);
    return 1;
}

void find_item(Player *player, Item item) {
    if(player->num_items < MAX_INVENTORY) {
        player->inventory[player->num_items++] = item;
        printf("You found a %s!\n", item.name);
    } else {
        printf("Your inventory is full! You cannot carry more items.\n");
    }
}

int main() {
    srand(time(NULL));
    Player player = {"Hero", 100, {}, 0};
    Monster monsters[MAX_MONSTERS];
    Item items[MAX_ITEMS];

    initialize_monsters(monsters);
    initialize_items(items);

    char choice[20];
    printf("Welcome to Mystic Forest Adventure!\n");
    print_player_status(player);

    while(player.health > 0) {
        printf("You enter a new area. Do you want to 'explore' or 'quit'? ");
        scanf("%s", choice);

        if(strcmp(choice, "explore") == 0) {
            int encounter = rand() % 10;
            if(encounter < 6) {
                int monster_index = rand() % MAX_MONSTERS;
                if(!battle(&player, &monsters[monster_index])) {
                    break; // Player lost
                }
            } else {
                int item_index = rand() % MAX_ITEMS;
                find_item(&player, items[item_index]);
            }
        } else if(strcmp(choice, "quit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Type 'explore' or 'quit'.\n");
        }
        print_player_status(player);
    }

    return 0;
}