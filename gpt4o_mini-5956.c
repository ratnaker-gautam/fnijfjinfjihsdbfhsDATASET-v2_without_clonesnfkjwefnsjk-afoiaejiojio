//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

typedef struct {
    char name[30];
    int health;
    int strength;
} Player;

typedef struct {
    char description[100];
    int exists;
    int damage;
} Enemy;

void print_intro() {
    printf("Welcome to the Dark Forest!\n");
    printf("You are an adventurer seeking fame, fortune, and glory.\n");
    printf("Beware! The forest is filled with dangerous creatures.\n");
    printf("Can you survive and uncover the secrets within?\n");
}

void initialize_player(Player *player) {
    strcpy(player->name, "Hero");
    player->health = 100;
    player->strength = 20;
}

void encounter_enemy(Player *player, Enemy *enemy) {
    if (enemy->exists) {
        printf("You encountered a monstrous beast!\n");
        printf("%s\n", enemy->description);
        printf("You have %d health.\n", player->health);
        printf("The beast deals %d damage!\n", enemy->damage);
        player->health -= enemy->damage;
        if (player->health <= 0) {
            printf("You have been defeated by the beast...\n");
            exit(0);
        } else {
            printf("You fought bravely!\n");
            printf("You have %d health left.\n", player->health);
        }
    }
}

void show_status(Player *player) {
    printf("Player: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Strength: %d\n", player->strength);
}

void perform_action(Player *player, Enemy *enemy) {
    char action[MAX_INPUT];
    printf("What would you like to do? (explore / rest / inspect): ");
    fgets(action, MAX_INPUT, stdin);
    action[strcspn(action, "\n")] = 0; // Remove newline character

    if (strcmp(action, "explore") == 0) {
        printf("You venture deeper into the forest...\n");

        // Randomly generate an enemy encounter
        if (rand() % 2) {
            enemy->exists = 1;
            strcpy(enemy->description, "A growling wolf leaps out at you!");
            enemy->damage = 15;
            encounter_enemy(player, enemy);
        } else {
            printf("You find an old abandoned cabin, but nothing seems amiss.\n");
        }
    } else if (strcmp(action, "rest") == 0) {
        printf("You rest for a while and regain some strength.\n");
        player->health += 10;
        if(player->health > 100) player->health = 100;
    } else if (strcmp(action, "inspect") == 0) {
        printf("You look around cautiously...\n");
        if (enemy->exists) {
            printf("Watch out! %s appears!\n", enemy->description);
        } else {
            printf("There is nothing of interest here.\n");
        }
    } else {
        printf("Invalid action! Try again.\n");
    }
}

int main() {
    Player player;
    Enemy enemy = {"", 0, 0};

    srand(time(NULL)); // Seed for random number generation
    print_intro();
    initialize_player(&player);

    while (player.health > 0) {
        show_status(&player);
        perform_action(&player, &enemy);
    }

    printf("Game Over. You did not survive the Dark Forest.\n");
    return 0;
}