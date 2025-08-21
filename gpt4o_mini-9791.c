//GPT-4o-mini DATASET v1.0 Category: Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_MONSTERS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int damage;
} Monster;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int treasure;
    int inventory_count;
    char inventory[MAX_INVENTORY][MAX_NAME_LENGTH];
} Player;

void initialize_monsters(Monster monsters[]) {
    strcpy(monsters[0].name, "Goblin");
    monsters[0].health = 30;
    monsters[0].damage = 5;

    strcpy(monsters[1].name, "Orc");
    monsters[1].health = 50;
    monsters[1].damage = 10;

    strcpy(monsters[2].name, "Dragon");
    monsters[2].health = 100;
    monsters[2].damage = 15;
}

void initialize_player(Player *player) {
    printf("Enter your player's name: ");
    scanf("%s", player->name);
    player->health = 100;
    player->treasure = 0;
    player->inventory_count = 0;
}

void print_inventory(Player *player) {
    printf("Inventory:\n");
    if(player->inventory_count == 0) {
        printf("Your inventory is empty.\n");
    } else {
        for(int i = 0; i < player->inventory_count; i++) {
            printf("%s\n", player->inventory[i]);
        }
    }
}

void encounter_monster(Player *player, Monster *monster) {
    printf("You have encountered a %s!\n", monster->name);
    while (player->health > 0 && monster->health > 0) {
        printf("Player Health: %d, %s Health: %d\n", player->health, monster->name, monster->health);
        
        // Player's turn
        printf("Do you want to (A)ttack or (R)un? ");
        char action;
        scanf(" %c", &action);
        
        if (action == 'A' || action == 'a') {
            monster->health -= 10; // Fixed player damage
            printf("You attacked the %s!\n", monster->name);
        } else if (action == 'R' || action == 'r') {
            printf("You ran away!\n");
            return;
        }
        
        // Monster's turn
        if (monster->health > 0) {
            player->health -= monster->damage;
            printf("The %s attacked you!\n", monster->name);
        }
    }

    if (player->health <= 0) {
        printf("You have been defeated by the %s...\n", monster->name);
    } else {
        printf("You defeated the %s!\n", monster->name);
        player->treasure += 10;  // Gain treasure
    }
}

void explore(Player *player, Monster monsters[]) {
    srand(time(0));
    int random_monster_index = rand() % MAX_MONSTERS;
    encounter_monster(player, &monsters[random_monster_index]);
}

int main() {
    Player player;
    Monster monsters[MAX_MONSTERS];
    char choice;

    initialize_monsters(monsters);
    initialize_player(&player);

    do {
        printf("\n--- Dungeon Adventure ---\n");
        printf("1. Explore the dungeon\n");
        printf("2. Check Inventory\n");
        printf("3. Exit Game\n");
        printf("Choose an action: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                explore(&player, monsters);
                break;
            case '2':
                print_inventory(&player);
                break;
            case '3':
                printf("Thank you for playing!\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    } while (choice != '3' && player.health > 0);

    return 0;
}