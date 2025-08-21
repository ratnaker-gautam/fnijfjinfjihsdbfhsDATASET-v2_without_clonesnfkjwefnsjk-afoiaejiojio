//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 10
#define NAME_LEN 20
#define DESCRIPTION_LEN 100

typedef struct {
    char name[NAME_LEN];
    char description[DESCRIPTION_LEN];
} Item;

typedef struct {
    char name[NAME_LEN];
    int health;
    Item inventory[MAX_INVENTORY];
    int inventory_count;
} Player;

void clear_console(){
    printf("\033[H\033[J");
}

void print_welcome_message() {
    printf("====================================\n");
    printf("        Welcome to Adventure Land!  \n");
    printf("====================================\n");
}

void initialize_player(Player *player) {
    strcpy(player->name, "Hero");
    player->health = 100;
    player->inventory_count = 0;
}

void add_item_to_inventory(Player *player, Item item) {
    if (player->inventory_count < MAX_INVENTORY) {
        player->inventory[player->inventory_count] = item;
        player->inventory_count++;
        printf("You have picked up: %s\n", item.name);
    } else {
        printf("Your inventory is full!\n");
    }
}

void print_inventory(Player *player) {
    printf("Inventory:\n");
    for (int i = 0; i < player->inventory_count; i++) {
        printf("- %s: %s\n", player->inventory[i].name, player->inventory[i].description);
    }
    if (player->inventory_count == 0) {
        printf("Your inventory is empty.\n");
    }
}

void encounter_monster(Player *player) {
    printf("A wild monster appeared!\n");
    printf("Do you want to (A)ttack or (R)un away? ");
    
    char action;
    scanf(" %c", &action);
    
    if (action == 'A' || action == 'a') {
        // 50% chance of victory
        if (rand() % 2) {
            printf("You defeated the monster!\n");
            Item loot = {"Monster Tooth", "A sharp tooth from a defeated monster."};
            add_item_to_inventory(player, loot);
        } else {
            printf("The monster defeated you...\n");
            player->health -= 20;
            printf("Your health is now: %d\n", player->health);
        }
    } else if (action == 'R' || action == 'r') {
        printf("You ran away safely.\n");
    } else {
        printf("Invalid action!\n");
    }
}

void explore(Player *player) {
    printf("You venture deeper into the forest...\n");
    int event = rand() % 3;
    
    if (event == 0) {
        printf("You found a healing potion!\n");
        Item potion = {"Healing Potion", "Restores 20 health points."};
        add_item_to_inventory(player, potion);
    } else if (event == 1) {
        encounter_monster(player);
    } else {
        printf("You found nothing of interest.\n");
    }
}

void show_status(Player *player) {
    printf("Player Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
}

int main() {
    srand(time(0)); // Seed random number generator
    
    Player player;
    initialize_player(&player);

    clear_console();
    print_welcome_message();

    int choice;
    while (player.health > 0) {
        printf("\nWhat would you like to do?\n");
        printf("1. Explore the forest\n");
        printf("2. Check inventory\n");
        printf("3. Show status\n");
        printf("4. Quit\n");
        
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                explore(&player);
                break;
            case 2:
                print_inventory(&player);
                break;
            case 3:
                show_status(&player);
                break;
            case 4:
                printf("Thank you for playing!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
        
        if (player.health <= 0) {
            printf("You have died... Game Over.\n");
        }
    }

    return 0;
}