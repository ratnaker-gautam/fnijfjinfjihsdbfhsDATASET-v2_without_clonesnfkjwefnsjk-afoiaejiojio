//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 5

typedef struct {
    int player_id;
    int score;
    bool is_active;
} Player;

Player players[MAX_PLAYERS];
int current_round = 0;
pthread_mutex_t lock;

void* player_turn(void* arg) {
    Player* p = (Player*)arg;

    // Each player will perform a bitwise AND operation to determine their score for this round
    for (int round = 0; round < MAX_ROUNDS; round++) {
        // Ensure this player is still active
        if (!p->is_active) {
            break;
        }

        // Simulate thinking time with a sleep
        sleep(rand() % 3);  
        
        // Compute new score using bitwise operations
        int score = (rand() % 100) & (round + 1); // Sample random score & round number
        pthread_mutex_lock(&lock);
        p->score += score;
        printf("Player %d: Round %d, Score gained: %d, Total Score: %d\n", p->player_id, round, score, p->score);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void initialize_players() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].score = 0;
        players[i].is_active = true;
    }
}

void print_final_scores() {
    printf("\nFinal Scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: Total Score: %d\n", players[i].player_id, players[i].score);
    }
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);
    
    srand(time(NULL)); // Seed for random number generation
    initialize_players();

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, player_turn, (void*)&players[i]);
    }

    // Join the threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_final_scores();
    pthread_mutex_destroy(&lock);
    return 0;
}