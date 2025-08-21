//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_PLAYERS 5
#define BUFFER_SIZE 256

typedef struct {
    int player_id;
    char sentence[BUFFER_SIZE];
    double time_taken;
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t lock;
int current_player = 0;

void *typing_test(void *arg) {
    Player *player = (Player *)arg;
    char input[BUFFER_SIZE];

    printf("Player %d, type the following sentence:\n", player->player_id);
    printf("\"%s\"\n", player->sentence);
    
    // Start timer
    clock_t start_time = clock();

    // Take input
    printf("Player %d: ", player->player_id);
    fgets(input, BUFFER_SIZE, stdin);

    // Stop timer
    clock_t end_time = clock();
    
    // Calculate time taken
    player->time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Remove new line character from input
    input[strcspn(input, "\n")] = 0;

    // Compare input with the original sentence
    if (strcmp(input, player->sentence) == 0) {
        printf("Player %d typed it correctly in %.2f seconds.\n", player->player_id, player->time_taken);
    } else {
        printf("Player %d typed it incorrectly.\n", player->player_id);
    }
    
    pthread_mutex_lock(&lock);
    current_player++;
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);

    // The sentence to be typed
    char sentence[] = "The quick brown fox jumps over the lazy dog.";
    
    // Initialize player data
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        strcpy(players[i].sentence, sentence);
    }

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_create(&threads[i], NULL, typing_test, (void *)&players[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", i + 1);
            return 1;
        }
        // Add a delay to simulate a turn-based entry
        sleep(1);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the results
    printf("\nTyping Test Results:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: Time Taken = %.2f seconds\n", players[i].player_id, players[i].time_taken);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}