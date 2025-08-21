//Falcon-180B DATASET v1.0 Category: Table Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 10

typedef struct {
    char name[20];
    int score;
    int money;
} Player;

void init_players(Player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
        players[i].money = 100;
    }
}

void print_players(Player players[]) {
    printf("Player Name\tScore\tMoney\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s\t\t%d\t\t$%d\n", players[i].name, players[i].score, players[i].money);
    }
}

void play_round(Player players[], int round_number) {
    int dice_roll;
    printf("Round %d:\n", round_number);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d's turn:\n", i+1);
        dice_roll = rand() % 6 + 1;
        printf("Dice roll: %d\n", dice_roll);
        players[i].score += dice_roll;
        if (players[i].score >= 21) {
            printf("Player %d wins the round!\n", i+1);
            break;
        }
    }
}

int main() {
    Player players[MAX_PLAYERS];
    init_players(players);
    srand(time(NULL));
    for (int round_number = 1; round_number <= MAX_ROUNDS; round_number++) {
        print_players(players);
        play_round(players, round_number);
        printf("\n");
    }
    return 0;
}