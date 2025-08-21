//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_PLAYERS 4 // Number of players
#define MAX_HEIGHT 5 // Maximum height of the pyramid

// Structure to pass data to threads
typedef struct {
    int player_id;
    int total_players;
} player_data;

// Function to print the pattern
void* print_pattern(void* arg) {
    player_data* data = (player_data*)arg;
    int player_id = data->player_id;
    int total_players = data->total_players;
    
    // Each player prints a part of the pyramid
    for (int i = player_id; i < MAX_HEIGHT; i += total_players) {
        // Print leading spaces
        for (int space = 0; space < MAX_HEIGHT - i - 1; space++) {
            printf(" ");
        }
        // Print stars for the current level
        for (int star = 0; star < 2 * i + 1; star++) {
            printf("*");
        }
        // New line after each row
        printf("\n");
    }
    return NULL;
}

int main() {
    pthread_t players[NUM_PLAYERS];
    player_data pdata[NUM_PLAYERS];

    // Create threads for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pdata[i].player_id = i;
        pdata[i].total_players = NUM_PLAYERS;
        if (pthread_create(&players[i], NULL, print_pattern, (void*)&pdata[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Join threads to ensure all players complete before exiting
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    return 0;
}