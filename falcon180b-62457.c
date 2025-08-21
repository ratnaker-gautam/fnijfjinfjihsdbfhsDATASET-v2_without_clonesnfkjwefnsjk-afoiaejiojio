//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 75

int cards[MAX_CARDS];
int players[MAX_PLAYERS];
int num_players;
int num_cards;

struct player_data {
    int player_id;
    int score;
};

void *bingo_thread(void *arg) {
    struct player_data *player_data = (struct player_data *) arg;
    int player_id = player_data->player_id;
    int score = player_data->score;

    int card_idx;
    for (card_idx = 0; card_idx < num_cards; card_idx++) {
        if (cards[card_idx] == score) {
            score++;
            printf("Player %d got a BINGO on card %d!\n", player_id, card_idx);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        cards[i] = rand() % 75 + 1;
    }

    printf("Enter the number of players: ");
    scanf("%d", &num_players);

    printf("Enter the number of cards each player will have: ");
    scanf("%d", &num_cards);

    int j;
    for (j = 0; j < num_players; j++) {
        printf("Enter the ID of player %d: ", j + 1);
        scanf("%d", &players[j]);
    }

    pthread_t threads[num_players];
    struct player_data data[num_players];

    int k;
    for (k = 0; k < num_players; k++) {
        data[k].player_id = players[k];
        data[k].score = 0;
        pthread_create(&threads[k], NULL, bingo_thread, &data[k]);
    }

    for (k = 0; k < num_players; k++) {
        pthread_join(threads[k], NULL);
    }

    return 0;
}