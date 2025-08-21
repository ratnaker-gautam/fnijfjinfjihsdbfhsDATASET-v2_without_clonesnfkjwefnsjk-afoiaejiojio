//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int items_count;
    char items[MAX_ITEMS][MAX_NAME_LENGTH];
} Player;

void init_player(Player *player) {
    strcpy(player->name, "Adventurer");
    player->health = 100;
    player->items_count = 0;
}

void display_intro() {
    printf("****************************************\n");
    printf("*           MYSTIC FOREST ADVENTURE   *\n");
    printf("****************************************\n");
    printf("Welcome to the Mystic Forest! Explore, gather items, and survive!\n");
    printf("You have a health of 100.\n");
    printf("Type 'exit' to leave the game anytime.\n");
    printf("****************************************\n\n");
}

void show_status(Player player) {
    printf("\nPlayer Status:\n");
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Items: ");
    for (int i = 0; i < player.items_count; i++) {
        printf("%s ", player.items[i]);
    }
    printf("\n-----------------------------------------\n");
}

void forest_action(Player *player) {
    printf("You are in a mystical forest. What would you like to do?\n");
    printf("1. Explore deeper into the forest\n");
    printf("2. Look for mushrooms\n");
    printf("3. Rest on a fallen tree\n");
    printf("4. Check Inventory\n");
    printf("Enter your action (1-4): ");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("You explore deeper into the forest and encounter a wild beast!\n");
            player->health -= 20;
            if (player->health <= 0) {
                printf("You have been defeated. Game Over!\n");
                exit(0);
            } else {
                printf("You fought bravely! Health: %d\n", player->health);
            }
            break;
        
        case 2:
            if (player->items_count < MAX_ITEMS) {
                printf("You found a mystical mushroom!\n");
                strcpy(player->items[player->items_count], "Mushroom");
                player->items_count++;
            } else {
                printf("Your inventory is full!\n");
            }
            break;

        case 3:
            printf("You take a rest. Your health improves by 10.\n");
            player->health += 10;
            if (player->health > 100) {
                player->health = 100; // Max health cap
            }
            break;

        case 4:
            show_status(*player);
            break;

        default:
            printf("Invalid choice! Try again.\n");
            break;
    }
}

int main() {
    Player player;
    init_player(&player);
    display_intro();

    char input[10];
    while (1) {
        forest_action(&player);
        printf("What do you want to do next? (type 'exit' to quit): ");
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
    }

    return 0;
}