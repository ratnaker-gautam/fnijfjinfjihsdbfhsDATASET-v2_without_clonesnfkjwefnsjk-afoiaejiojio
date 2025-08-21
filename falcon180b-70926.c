//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100
#define MAX_BINGO 5

struct player {
    char name[20];
    int cards[MAX_CARDS];
};

struct bingo {
    int numbers[MAX_BINGO];
    int count;
};

void generate_card(int card[], int size) {
    for (int i = 0; i < size; i++) {
        card[i] = rand() % 100;
    }
}

void generate_bingo(struct bingo* bingo, int size) {
    for (int i = 0; i < size; i++) {
        bingo->numbers[i] = rand() % 100;
    }
}

int check_bingo(struct player* player, struct bingo* bingo) {
    for (int i = 0; i < bingo->count; i++) {
        int found = 0;
        for (int j = 0; j < MAX_CARDS; j++) {
            if (player->cards[j] == bingo->numbers[i]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int num_players = rand() % MAX_PLAYERS + 1;
    struct player players[MAX_PLAYERS];
    for (int i = 0; i < num_players; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        for (int j = 0; j < MAX_CARDS; j++) {
            generate_card(players[i].cards, 5);
        }
    }

    int num_bingos = rand() % MAX_BINGO + 1;
    struct bingo bingos[MAX_BINGO];
    for (int i = 0; i < num_bingos; i++) {
        generate_bingo(&bingos[i], 5);
    }

    int winners = 0;
    for (int i = 0; i < num_players; i++) {
        if (check_bingo(&players[i], &bingos[0])) {
            winners++;
        }
    }

    printf("There are %d winners!\n", winners);
    return 0;
}