//Falcon-180B DATASET v1.0 Category: Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 5

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} Player;

void generate_player(Player* player) {
    sprintf(player->name, "Player %d", player->health);
    player->health = rand() % 50 + 1;
    player->attack = rand() % 10 + 1;
    player->defense = rand() % 10 + 1;
}

int fight(Player attacker, Player defender) {
    int attack_power = attacker.attack - defender.defense;
    if (attack_power > 0) {
        defender.health -= attack_power;
        if (defender.health <= 0) {
            printf("Player %s has been defeated!\n", defender.name);
            return 1;
        }
    } else {
        printf("Player %s's attack was blocked by Player %s.\n", attacker.name, defender.name);
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        generate_player(&players[i]);
    }

    int round = 1;
    while (round <= MAX_ROUNDS && MAX_PLAYERS > 1) {
        for (int i = 0; i < MAX_PLAYERS - 1; i++) {
            for (int j = i + 1; j < MAX_PLAYERS; j++) {
                fight(players[i], players[j]);
            }
        }
        round++;
    }

    if (MAX_PLAYERS == 1) {
        printf("All players have been defeated except Player %s who is the winner!\n", players[0].name);
    } else {
        printf("There are %d players left.\n", MAX_PLAYERS);
    }

    return 0;
}