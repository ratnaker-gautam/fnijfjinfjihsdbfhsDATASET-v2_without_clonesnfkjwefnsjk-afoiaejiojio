//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    unsigned int health;
    unsigned int attack;
    unsigned int defense;
} Player;

void print_player(Player *player) {
    printf("%s\n", player->name);
    printf("Health: %u\n", player->health);
    printf("Attack: %u\n", player->attack);
    printf("Defense: %u\n\n");
}

void battle(Player *player1, Player *player2) {
    unsigned int damage = player1->attack - player2->defense;
    if (damage > 0) {
        player2->health -= damage;
    }
}

int main() {
    Player players[] = {
        {"Player 1", 100, 10, 5},
        {"Player 2", 100, 10, 5},
        {"Player 3", 100, 10, 5},
        {"Player 4", 100, 10, 5}
    };

    int num_players = sizeof(players) / sizeof(Player);

    for (int i = 0; i < num_players; i++) {
        print_player(&players[i]);
    }

    for (int i = 0; i < num_players; i++) {
        for (int j = i + 1; j < num_players; j++) {
            battle(&players[i], &players[j]);
        }
    }

    for (int i = 0; i < num_players; i++) {
        print_player(&players[i]);
    }

    return 0;
}