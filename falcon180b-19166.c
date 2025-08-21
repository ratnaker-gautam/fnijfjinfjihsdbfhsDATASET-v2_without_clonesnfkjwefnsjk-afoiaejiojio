//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

void init_player(Player* p, char* name) {
    strncpy(p->name, name, MAX_NAME_LENGTH);
    p->score = 0;
}

int main() {
    int num_players;
    char input[MAX_NAME_LENGTH];
    Player players[MAX_PLAYERS];

    printf("Enter the number of players (up to %d): ", MAX_PLAYERS);
    scanf("%d", &num_players);

    for (int i = 0; i < num_players; i++) {
        printf("Enter player %d's name: ", i+1);
        scanf("%s", input);
        init_player(&players[i], input);
    }

    int current_player = 0;
    while (1) {
        printf("\n%s's turn\n", players[current_player].name);
        int choice;
        printf("1. Roll the dice\n2. Pay rent\n3. Collect rent\n4. Buy property\n5. End turn\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Roll the dice
                int dice1 = rand() % 6 + 1;
                int dice2 = rand() % 6 + 1;
                printf("You rolled %d and %d\n", dice1, dice2);
                break;
            case 2:
                // Pay rent
                printf("Enter the amount of rent to pay: ");
                int rent;
                scanf("%d", &rent);
                players[current_player].score -= rent;
                break;
            case 3:
                // Collect rent
                printf("Enter the amount of rent to collect: ");
                int collect;
                scanf("%d", &collect);
                players[current_player].score += collect;
                break;
            case 4:
                // Buy property
                printf("Enter the price of the property: ");
                int price;
                scanf("%d", &price);
                players[current_player].score -= price;
                break;
            case 5:
                // End turn
                current_player = (current_player + 1) % num_players;
                break;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}