//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

typedef struct {
    int num;
    int marked;
} Card;

typedef struct {
    int id;
    char name[20];
    Card cards[MAX_CARDS];
} Player;

void init_card(Card* card) {
    card->num = rand() % 75 + 1;
    card->marked = 0;
}

void init_player(Player* player) {
    player->id = rand() % MAX_PLAYERS + 1;
    player->name[0] = '\0';
    for (int i = 0; i < MAX_CARDS; i++) {
        init_card(&player->cards[i]);
    }
}

void print_card(Card card) {
    if (card.marked) {
        printf("*");
    } else {
        printf("%d", card.num);
    }
}

void print_player(Player player) {
    printf("Player %d: %s\n", player.id, player.name);
    for (int i = 0; i < MAX_CARDS; i++) {
        print_card(player.cards[i]);
        printf("\n");
    }
}

int is_bingo(Card cards[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        if (!cards[i].marked) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        init_player(&players[i]);
    }

    int turn = 1;
    int winner = -1;

    while (winner == -1) {
        int num = rand() % 75 + 1;
        printf("Turn %d: %d\n", turn, num);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            for (int j = 0; j < MAX_CARDS; j++) {
                if (players[i].cards[j].num == num) {
                    if (!players[i].cards[j].marked) {
                        players[i].cards[j].marked = 1;
                        print_player(players[i]);
                        if (is_bingo(players[i].cards)) {
                            winner = i + 1;
                            break;
                        }
                    }
                }
            }
        }
        turn++;
    }

    printf("Winner: Player %d\n", winner);

    return 0;
}