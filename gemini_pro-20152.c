//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BALLS 75
#define NUM_CARDS 100

typedef struct {
    int numbers[NUM_BALLS];
    int marked[NUM_BALLS];
    int bingo;
} Card;

typedef struct {
    int ball;
    pthread_mutex_t mutex;
} Ball;

Card cards[NUM_CARDS];
Ball ball;

void *thread_func(void *arg) {
    int i, j;
    Card *card = (Card *)arg;

    while (!card->bingo) {
        pthread_mutex_lock(&ball.mutex);
        if (ball.ball != -1) {
            for (i = 0; i < NUM_BALLS; i++) {
                if (card->numbers[i] == ball.ball) {
                    card->marked[i] = 1;
                    break;
                }
            }

            int bingo = 1;
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 5; j++) {
                    if (!card->marked[i * 5 + j]) {
                        bingo = 0;
                        break;
                    }
                }
                if (bingo) {
                    break;
                }
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 5; j++) {
                    if (!card->marked[j * 5 + i]) {
                        bingo = 0;
                        break;
                    }
                }
                if (bingo) {
                    break;
                }
            }
            if (bingo) {
                card->bingo = 1;
            }
        }
        pthread_mutex_unlock(&ball.mutex);
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_CARDS];

    srand(time(NULL));

    for (i = 0; i < NUM_CARDS; i++) {
        for (j = 0; j < NUM_BALLS; j++) {
            cards[i].numbers[j] = rand() % NUM_BALLS + 1;
        }
        cards[i].bingo = 0;
    }

    ball.ball = -1;
    pthread_mutex_init(&ball.mutex, NULL);

    for (i = 0; i < NUM_CARDS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &cards[i]);
    }

    for (i = 0; i < NUM_BALLS; i++) {
        pthread_mutex_lock(&ball.mutex);
        ball.ball = rand() % NUM_BALLS + 1;
        pthread_mutex_unlock(&ball.mutex);

        for (j = 0; j < NUM_CARDS; j++) {
            if (cards[j].bingo) {
                printf("Card %d won!\n", j);
            }
        }
    }

    for (i = 0; i < NUM_CARDS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&ball.mutex);

    return 0;
}