//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define BINGO_CALLS_LIMIT 75
#define BINGO_SIZE 5

typedef struct {
    int id;
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
    pthread_mutex_t lock;
} Player;

int drawn_numbers[BINGO_CALLS_LIMIT];
int drawn_count = 0;
bool game_over = false;

void* player_thread(void* arg);
void draw_number();
void initialize_player_card(Player* player);
bool check_bingo(Player* player);
void print_card(Player* player);

int main() {
    srand(time(NULL));
    pthread_t players[MAX_PLAYERS];
    Player player_data[MAX_PLAYERS];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_data[i].id = i + 1;
        pthread_mutex_init(&player_data[i].lock, NULL);
        initialize_player_card(&player_data[i]);
        pthread_create(&players[i], NULL, player_thread, (void*)&player_data[i]);
    }

    // Drawing numbers until a player wins
    while (!game_over && drawn_count < BINGO_CALLS_LIMIT) {
        draw_number();
    }

    // Joining player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    printf("Game over! All players have completed their games.\n");
    return 0;
}

void* player_thread(void* arg) {
    Player* player = (Player*)arg;

    while (!game_over) {
        pthread_mutex_lock(&player->lock);
        for (int i = 0; i < drawn_count; i++) {
            int number = drawn_numbers[i];
            for (int row = 0; row < BINGO_SIZE; row++) {
                for (int col = 0; col < BINGO_SIZE; col++) {
                    if (player->card[row][col] == number) {
                        player->marked[row][col] = true;
                    }
                }
            }
        }

        if (check_bingo(player)) {
            printf("Player %d wins!\n", player->id);
            game_over = true;
        }
        pthread_mutex_unlock(&player->lock);
        usleep(100000); // Sleeping for a short while
    }

    return NULL;
}

void draw_number() {
    if (drawn_count < BINGO_CALLS_LIMIT) {
        int number;
        do {
            number = rand() % 75 + 1; // Numbers from 1 to 75
        } while (drawn_count > 0 && (number == drawn_numbers[drawn_count - 1]));

        drawn_numbers[drawn_count++] = number;
        printf("Drawn number: %d\n", number);
        usleep(500000); // Simulate delay in drawing
    }
}

void initialize_player_card(Player* player) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            bool unique;
            do {
                unique = true;
                player->card[row][col] = rand() % 75 + 1; // Numbers from 1 to 75
                for (int r = 0; r < row; r++) {
                    for (int c = 0; c < BINGO_SIZE; c++) {
                        if (player->card[row][col] == player->card[r][c]) {
                            unique = false;
                        }
                    }
                }
            } while (!unique);
        }
    }
    print_card(player);
}

bool check_bingo(Player* player) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows
        if (player->marked[i][0] && player->marked[i][1] &&
            player->marked[i][2] && player->marked[i][3] && player->marked[i][4]) {
            return true;
        }
        // Check columns
        if (player->marked[0][i] && player->marked[1][i] &&
            player->marked[2][i] && player->marked[3][i] && player->marked[4][i]) {
            return true;
        }
    }
    // Check diagonals
    if (player->marked[0][0] && player->marked[1][1] && 
        player->marked[2][2] && player->marked[3][3] && 
        player->marked[4][4]) {
        return true;
    }
    
    if (player->marked[0][BINGO_SIZE - 1] && player->marked[1][BINGO_SIZE - 2] && 
        player->marked[2][BINGO_SIZE - 3] && player->marked[3][BINGO_SIZE - 4] && 
        player->marked[4][BINGO_SIZE - 5]) {
        return true;
    }
    return false;
}

void print_card(Player* player) {
    printf("Player %d's Bingo Card:\n", player->id);
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            printf("%2d ", player->card[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}