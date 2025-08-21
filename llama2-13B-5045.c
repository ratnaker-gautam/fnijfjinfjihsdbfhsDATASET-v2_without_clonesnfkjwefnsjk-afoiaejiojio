//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_DAMAGE 50
#define MAX_GOLD 1000

typedef struct {
    int health;
    int damage;
    int gold;
} player_t;

player_t player;

void init_player(void) {
    player.health = MAX_HEALTH;
    player.damage = 10;
    player.gold = 500;
}

void game_loop(void) {
    int choice;
    char command[10];

    printf("Welcome to the medieval adventure game!\n");
    printf("You are a brave knight with %d health points and a sword that deals %d damage.\n", player.health, player.damage);
    printf("You have %d gold coins.\n", player.gold);

    while (1) {
        printf("What would you like to do?\n");
        fgets(command, 10, stdin);
        choice = strtol(command, NULL, 10);

        switch (choice) {
            case 1: // move north
                printf("You move north and find a dragon! It's not happy to see you...\n");
                player.health -= 20;
                break;

            case 2: // move south
                printf("You move south and find a village. The villagers are friendly and offer you food and shelter.\n");
                player.health += 50;
                player.gold += 500;
                break;

            case 3: // attack
                printf("You attack a nearby monster and deal %d damage.\n", player.damage);
                break;

            case 4: // use item
                printf("You use a potion to heal yourself for %d health points.\n", player.health + 50);
                break;

            case 0: // quit
                printf("You decide to quit the game. Goodbye!");
                return;
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_player();
    game_loop();
    return 0;
}