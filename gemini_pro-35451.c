//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    int defense;
} Player;

void attack(Player *attacker, Player *defender) {
    int damage = attacker->attack - defender->defense;
    if (damage > 0) {
        defender->health -= damage;
    }
}

int main() {
    Player players[MAX_PLAYERS];

    // Get player names
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter player %d's name: ", i + 1);
        scanf("%s", players[i].name);
    }

    // Set player stats
    players[0].health = 100;
    players[0].attack = 10;
    players[0].defense = 5;

    players[1].health = 100;
    players[1].attack = 12;
    players[1].defense = 4;

    players[2].health = 100;
    players[2].attack = 15;
    players[2].defense = 3;

    players[3].health = 100;
    players[3].attack = 18;
    players[3].defense = 2;

    // Game loop
    while (1) {
        // Get player input
        for (int i = 0; i < MAX_PLAYERS; i++) {
            int choice;
            printf("%s's turn: ", players[i].name);
            printf("1. Attack\n2. Defend\n3. Quit\n");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    // Attack another player
                    int target;
                    printf("Who do you want to attack? (1-%d): ", MAX_PLAYERS);
                    scanf("%d", &target);
                    if (target < 1 || target > MAX_PLAYERS) {
                        printf("Invalid target\n");
                        continue;
                    }
                    attack(&players[i], &players[target - 1]);
                    break;
                case 2:
                    // Defend
                    printf("%s is now defending\n", players[i].name);
                    break;
                case 3:
                    // Quit the game
                    return 0;
                default:
                    printf("Invalid choice\n");
            }
        }

        // Check if any players have died
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].health <= 0) {
                printf("%s has died!\n", players[i].name);
                return 0;
            }
        }
    }

    return 0;
}