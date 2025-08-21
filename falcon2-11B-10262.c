//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[100];
    int score;
} Player;

void print_player(Player player) {
    printf("Name: %s, Score: %d\n", player.name, player.score);
}

int compare_players(const void *a, const void *b) {
    const Player *player1 = (const Player *)a;
    const Player *player2 = (const Player *)b;

    if (player1->score == player2->score) {
        return 0;
    }
    else if (player1->score > player2->score) {
        return -1;
    }
    else {
        return 1;
    }
}

void play_poker() {
    srand(time(0));
    int num_players = 4;
    Player players[num_players];

    for (int i = 0; i < num_players; i++) {
        printf("Enter player name: ");
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].score = rand() % 100;
    }

    qsort(players, num_players, sizeof(Player), compare_players);

    for (int i = 0; i < num_players; i++) {
        print_player(players[i]);
        printf("\n");
    }
}

int main() {
    play_poker();
    return 0;
}