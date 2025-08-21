//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MAX_FIB_NUM 30

sem_t semaphore;
int fib_sequence[MAX_FIB_NUM];
int player_count = 0;
int round_number = 0;

void* player(void* player_no) {
    int player_id = *((int*)player_no);
    int fib_num = 0;

    while (fib_num < MAX_FIB_NUM) {
        // Wait for the semaphore
        sem_wait(&semaphore);

        // If it's the player's turn
        if (player_count < MAX_PLAYERS) {
            if (fib_num <= 1) {
                fib_sequence[fib_num] = fib_num;
            } else {
                fib_sequence[fib_num] = fib_sequence[fib_num - 1] + fib_sequence[fib_num - 2];
            }

            printf("Player %d calculated Fibonacci number %d: %d\n", player_id, fib_num, fib_sequence[fib_num]);

            player_count++;
            fib_num++;
            printf("Round %d completed. Moving to next player...\n\n", round_number);
        }
        
        // Signal the semaphore for the next player
        sem_post(&semaphore);

        // Add a small delay to simulate thinking time
        usleep(500000);
    }
    return NULL;
}

void* round_manager(void* arg) {
    while (player_count < MAX_FIB_NUM) {
        sleep(1);  // Wait before starting a new round
        round_number++;
        printf("=== Round %d ===\n", round_number);
        player_count = 0; // Reset player count for the new round
        
        // Initialize players for the new round
        for (int i = 0; i < MAX_PLAYERS; i++) {
            sem_post(&semaphore);
        }
    }
    return NULL;
}

int main() {
    pthread_t players[MAX_PLAYERS];
    pthread_t manager;
    int player_ids[MAX_PLAYERS];

    // Initialize the semaphore to 0
    sem_init(&semaphore, 0, 1);

    // Create the round manager thread
    pthread_create(&manager, NULL, round_manager, NULL);

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i + 1; // Assign player IDs
        pthread_create(&players[i], NULL, player, &player_ids[i]);
    }

    // Join all player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Wait for the round manager to finish
    pthread_join(manager, NULL);

    // Display the final Fibonacci sequence
    printf("Final Fibonacci Sequence:\n");
    for (int i = 0; i < MAX_FIB_NUM; i++) {
        printf("%d ", fib_sequence[i]);
    }
    printf("\n");

    // Destroy the semaphore
    sem_destroy(&semaphore);
    return 0;
}