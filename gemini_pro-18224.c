//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CARDS 16

typedef struct Card {
    int value;
    bool flipped;
} Card;

Card deck[NUM_CARDS];
bool game_over = false;
sem_t sem_flip, sem_match;

// Fisher-Yates shuffle
void shuffle_deck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % (NUM_CARDS - i);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

void init_game() {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i / 2;
        deck[i].flipped = false;
    }
    shuffle_deck();
    sem_init(&sem_flip, 0, NUM_CARDS);
    sem_init(&sem_match, 0, 0);
}

void* card_flip(void* arg) {
    while (!game_over) {
        sem_wait(&sem_flip);
        if (game_over) break;
        int card_index = *(int*)arg;
        if (!deck[card_index].flipped) {
            deck[card_index].flipped = true;
            printf("Card %d flipped: %d\n", card_index, deck[card_index].value);
        }
        sem_post(&sem_match);
    }
    pthread_exit(NULL);
}

void* card_match() {
    int flipped_cards[2] = {-1, -1};
    while (!game_over) {
        sem_wait(&sem_match);
        if (game_over) break;
        for (int i = 0; i < NUM_CARDS; i++) {
            if (deck[i].flipped) {
                if (flipped_cards[0] == -1) {
                    flipped_cards[0] = i;
                } else if (flipped_cards[1] == -1) {
                    flipped_cards[1] = i;
                    if (deck[flipped_cards[0]].value == deck[flipped_cards[1]].value) {
                        printf("Match found: %d and %d\n", deck[flipped_cards[0]].value, deck[flipped_cards[1]].value);
                        deck[flipped_cards[0]].flipped = false;
                        deck[flipped_cards[1]].flipped = false;
                        int num_flipped = 0;
                        for (int j = 0; j < NUM_CARDS; j++) {
                            if (deck[j].flipped) num_flipped++;
                        }
                        if (num_flipped == 0) {
                            printf("All cards matched! Game over.\n");
                            game_over = true;
                        }
                    } else {
                        printf("Cards don't match: %d and %d\n", deck[flipped_cards[0]].value, deck[flipped_cards[1]].value);
                        deck[flipped_cards[0]].flipped = false;
                        deck[flipped_cards[1]].flipped = false;
                    }
                    flipped_cards[0] = -1;
                    flipped_cards[1] = -1;
                }
            }
        }
        sem_post(&sem_flip);
    }
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    init_game();
    pthread_t flip_threads[NUM_CARDS], match_thread;
    for (int i = 0; i < NUM_CARDS; i++) {
        pthread_create(&flip_threads[i], NULL, card_flip, &i);
    }
    pthread_create(&match_thread, NULL, card_match, NULL);
    for (int i = 0; i < NUM_CARDS; i++) {
        pthread_join(flip_threads[i], NULL);
    }
    pthread_join(match_thread, NULL);
    return 0;
}