//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 75
#define MAX_NUMBERS 75
#define MAX_ROWS 5
#define MAX_COLS 5

typedef struct {
    int id;
    int cards[MAX_CARDS];
} Player;

typedef struct {
    int id;
    int rows[MAX_ROWS];
    int cols[MAX_COLS];
} BingoCard;

void *generate_card(void *arg) {
    int id = *(int *) arg;
    BingoCard *card = (BingoCard *) malloc(sizeof(BingoCard));
    card->id = id;

    for (int i = 0; i < MAX_ROWS; i++) {
        card->rows[i] = rand() % 15 + 1;
    }

    for (int j = 0; j < MAX_COLS; j++) {
        card->cols[j] = rand() % 15 + 1;
    }

    printf("Generated card for player %d:\n", id);
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", card->rows[i] * MAX_COLS + card->cols[j]);
        }
        printf("\n");
    }

    return (void *) card;
}

void *play_game(void *arg) {
    int id = *(int *) arg;
    int cards[MAX_CARDS];
    int num_cards = 0;

    srand(time(NULL) + id);

    for (int i = 0; i < MAX_CARDS; i++) {
        cards[i] = rand() % 75 + 1;
        num_cards++;

        if (num_cards == MAX_CARDS) {
            break;
        }
    }

    printf("Player %d has %d cards:\n", id, num_cards);
    for (int i = 0; i < num_cards; i++) {
        printf("%d ", cards[i]);
    }
    printf("\n");

    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    int players[MAX_PLAYERS];
    int cards[MAX_PLAYERS][MAX_CARDS];

    srand(time(NULL));

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i] = i;
        for (int j = 0; j < MAX_CARDS; j++) {
            cards[i][j] = rand() % 75 + 1;
        }
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, generate_card, (void *) &players[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, play_game, (void *) &players[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}