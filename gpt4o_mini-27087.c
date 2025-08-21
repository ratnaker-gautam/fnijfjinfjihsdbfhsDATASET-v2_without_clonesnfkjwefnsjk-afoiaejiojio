//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10

typedef struct {
    char name[30];
    int power;
} Item;

typedef struct {
    char name[30];
    int health;
    int strength;
    Item inventory[MAX_ITEMS];
    int itemCount;
} Player;

void initializePlayer(Player *player) {
    strcpy(player->name, "Adventurer");
    player->health = 100;
    player->strength = 10;
    player->itemCount = 0;
}

void displayStatus(Player *player) {
    printf("\nPlayer: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Strength: %d\n", player->strength);
    printf("Items in inventory: %d\n\n", player->itemCount);
}

void addItem(Player *player, const char *itemName, int itemPower) {
    if (player->itemCount < MAX_ITEMS) {
        strcpy(player->inventory[player->itemCount].name, itemName);
        player->inventory[player->itemCount].power = itemPower;
        player->itemCount++;
        printf("You have picked up: %s (Power: %d)\n", itemName, itemPower);
    } else {
        printf("Your inventory is full! Can't add %s.\n", itemName);
    }
}

void encounter(Player *player) {
    int event = rand() % 3;
    switch (event) {
        case 0:
            printf("You encounter a friendly elf who gifts you a magical sword!\n");
            addItem(player, "Magical Sword", 20);
            break;
        case 1:
            printf("You stumble across a wild beast!\n");
            printf("Fight or flee? (figh/flee): ");
            char choice[5];
            scanf("%s", choice);
            if (strcmp(choice, "fight") == 0) {
                printf("You bravely fought and lost 20 health!\n");
                player->health -= 20;
            } else {
                printf("You managed to escape safely.\n");
            }
            break;
        case 2:
            printf("You find a hidden path and gain 10 health!\n");
            player->health += 10;
            break;
    }
}

void explore(Player *player) {
    printf("\nYou venture deeper into the forest...\n");
    encounter(player);
}

void rest(Player *player) {
    printf("\nYou find a safe spot to rest and regain strength.\n");
    player->health += 15;
    if (player->health > 100) player->health = 100;
    printf("Health restored! Current Health: %d\n", player->health);
}

int main() {
    srand(time(NULL));
    Player player;
    initializePlayer(&player);

    int isPlaying = 1;
    while (isPlaying) {
        displayStatus(&player);

        printf("What would you like to do? (explore/rest/quit): ");
        char action[10];
        scanf("%s", action);

        if (strcmp(action, "explore") == 0) {
            explore(&player);
        } else if (strcmp(action, "rest") == 0) {
            rest(&player);
        } else if (strcmp(action, "quit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            isPlaying = 0;
        } else {
            printf("Invalid command! Try again.\n");
        }

        if (player.health <= 0) {
            printf("You have succumbed to your injuries. Game Over!\n");
            isPlaying = 0;
        }
    }

    return 0;
}