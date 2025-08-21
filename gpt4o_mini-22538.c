//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define NUM_PLAYERS 2
#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

typedef struct {
    int player_id;
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
    pthread_mutex_t *mutex;
} Player;

typedef struct {
    int drawn_numbers[BINGO_NUMBERS];
    pthread_mutex_t *mutex;
} BingoCaller;

void *player_func(void *arg);
void *caller_func(void *arg);
void mark_number(Player *player, int number);
bool check_bingo(Player *player);

int main() {
    srand(time(NULL));
    
    pthread_t players[NUM_PLAYERS];
    pthread_t caller;
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

    BingoCaller bingo_caller;
    memset(bingo_caller.drawn_numbers, 0, sizeof(bingo_caller.drawn_numbers));
    bingo_caller.mutex = &mutex;

    Player players_data[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players_data[i].player_id = i;
        players_data[i].mutex = &mutex;
        memset(players_data[i].marked, false, sizeof(players_data[i].marked));

        // Generate a random Bingo card
        int numbers[BINGO_NUMBERS] = {0};
        for (int j = 0; j < BINGO_NUMBERS; j++) {
            numbers[j] = j + 1; // Numbers 1 to 75
        }
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                int random_index = rand() % (BINGO_NUMBERS - j * BINGO_SIZE - k);
                players_data[i].card[j][k] = numbers[random_index];
                numbers[random_index] = numbers[BINGO_NUMBERS - j * BINGO_SIZE - k - 1]; // Swap last with selected
            }
        }

        pthread_create(&players[i], NULL, player_func, (void *)&players_data[i]);
    }

    pthread_create(&caller, NULL, caller_func, (void *)&bingo_caller);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_cancel(caller);
    pthread_join(caller, NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}

void *player_func(void *arg) {
    Player *player = (Player *)arg;

    printf("Player %d's Bingo Card:\n", player->player_id + 1);
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", player->card[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    while (true) {
        sleep(1); // Let the caller call numbers asynchronously
        if (check_bingo(player)) {
            printf("Player %d shouts BINGO!\n", player->player_id + 1);
            break;
        }
    }
    return NULL;
}

void *caller_func(void *arg) {
    BingoCaller *caller = (BingoCaller *)arg;
    int number;

    for (int i = 0; i < BINGO_NUMBERS; i++) {
        sleep(1); // Simulate time taken to call a number

        pthread_mutex_lock(caller->mutex);
        number = rand() % BINGO_NUMBERS + 1;
        caller->drawn_numbers[i] = number;
        printf("Caller announces number: %d\n", number);
        pthread_mutex_unlock(caller->mutex);
    }
    return NULL;
}

void mark_number(Player *player, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (player->card[i][j] == number) {
                player->marked[i][j] = true;
            }
        }
    }
}

bool check_bingo(Player *player) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true;
        bool column_bingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!player->marked[i][j]) {
                row_bingo = false;
            }
            if (!player->marked[j][i]) {
                column_bingo = false;
            }
        }
        if (row_bingo || column_bingo) {
            return true;
        }
    }

    // Check diagonals
    bool diagonal_bingo1 = true, diagonal_bingo2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!player->marked[i][i]) {
            diagonal_bingo1 = false;
        }
        if (!player->marked[i][BINGO_SIZE - 1 - i]) {
            diagonal_bingo2 = false;
        }
    }
    return diagonal_bingo1 || diagonal_bingo2;
}