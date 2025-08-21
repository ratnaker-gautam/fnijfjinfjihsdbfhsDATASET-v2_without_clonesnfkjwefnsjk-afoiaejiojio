//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYER_HEALTH 100
#define MAX_ENEMY_HEALTH 50

typedef struct Character {
    int health;
    char name[20];
    int attack;
    int defense;
} Character;

Character player;
Character enemy;

void initializeCharacters() {
    player.health = MAX_PLAYER_HEALTH;
    player.attack = 15;
    player.defense = 5;
    strcpy(player.name, "Hero");

    enemy.health = MAX_ENEMY_HEALTH;
    enemy.attack = 10;
    enemy.defense = 2;
    strcpy(enemy.name, "Goblin");
}

void battle() {
    int playerTurn = 1;

    while (player.health > 0 && enemy.health > 0) {
        if (playerTurn) {
            int damage = player.attack - enemy.defense;
            enemy.health -= damage;
            printf("You attacked %s with %d damage. Their health is now %d.\n", enemy.name, damage, enemy.health);
        } else {
            int damage = enemy.attack - player.defense;
            player.health -= damage;
            printf("%s attacked you with %d damage. Your health is now %d.\n", enemy.name, damage, player.health);
        }

        playerTurn = !playerTurn;
    }

    if (player.health <= 0) {
        printf("You have been defeated. Game over.\n");
    } else {
        printf("You have won! Congratulations!\n");
    }
}

int main() {
    initializeCharacters();
    battle();

    return 0;
}