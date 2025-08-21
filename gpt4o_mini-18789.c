//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define MAX_TEXT_LENGTH 512
#define MIN_SUMMARY_LENGTH 50

typedef struct {
    int player_id;
    char text[MAX_TEXT_LENGTH];
} Player;

Player players[MAX_PLAYERS];
int current_player = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* summarize_text(void* arg) {
    Player* player = (Player*)arg;
    
    // Simple text summarization logic: get the first few words
    char summary[MIN_SUMMARY_LENGTH + 1];
    const char* token = strtok(player->text, " ");
    int word_count = 0;

    while (token != NULL && word_count < MIN_SUMMARY_LENGTH/3) {
        strncat(summary, token, sizeof(summary) - strlen(summary) - 1);
        strncat(summary, " ", sizeof(summary) - strlen(summary) - 1);
        word_count++;
        token = strtok(NULL, " ");
    }
    
    summary[sizeof(summary) - 1] = '\0'; // Ensure null termination
    printf("Player %d Summary: %s\n", player->player_id, summary);
    
    return NULL;
}

void* player_input(void* arg) {
    int player_id = *(int*)arg;

    printf("Player %d, enter your text: ", player_id);
    pthread_mutex_lock(&mutex);
    fgets(players[current_player].text, MAX_TEXT_LENGTH, stdin);
    players[current_player].player_id = player_id;
    
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, summarize_text, (void*)&players[current_player]);

    pthread_mutex_unlock(&mutex);
    
    pthread_join(thread_id, NULL);
    
    current_player++;
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];

    printf("Welcome to the Multiplayer Text Summarizer!\n");

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, player_input, (void*)&player_ids[i]);
    }

    // Wait for all player threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have completed input.\n");
    return 0;
}