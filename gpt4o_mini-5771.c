//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_TEXT 5000
#define MAX_PLAYERS 5
#define MAX_SENTENCES 100
#define MAX_LENGTH 100

typedef struct {
    int player_id;
    char* input_text;
    char summary[MAX_TEXT];
} PlayerData;

void *summarize_text(void *data) {
    PlayerData *player = (PlayerData *)data;
    char *text = player->input_text;
    
    // Initialize frequency array
    int freq[MAX_SENTENCES] = {0};
    char *sentences[MAX_SENTENCES];
    char delimiter[] = ".!?"; // to split sentences
    int count = 0;

    // Tokenize the text into sentences
    char *token = strtok(text, delimiter);
    while (token != NULL && count < MAX_SENTENCES) {
        sentences[count] = token;
        freq[count] = strlen(token); // Using length as frequency for simplification
        count++;
        token = strtok(NULL, delimiter);
    }

    // Find the top 3 sentences based on "frequency"
    int highest_indices[3] = {-1, -1, -1};
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 3; j++) {
            if (highest_indices[j] == -1 || freq[i] > freq[highest_indices[j]]) {
                for (int k = 2; k > j; k--) {
                    highest_indices[k] = highest_indices[k-1];
                }
                highest_indices[j] = i;
                break;
            }
        }
    }

    // Construct summary
    strcpy(player->summary, "Summary for Player ");
    char player_id[10];
    snprintf(player_id, sizeof(player_id), "%d:\n", player->player_id);
    strcat(player->summary, player_id);
    for (int i = 0; i < 3 && highest_indices[i] != -1; i++) {
        strcat(player->summary, sentences[highest_indices[i]]);
        strcat(player->summary, ". ");
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    PlayerData players[MAX_PLAYERS];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].input_text = malloc(MAX_TEXT);
        if (players[i].input_text == NULL) {
            fprintf(stderr, "Memory allocation failed!\n");
            return 1;
        }

        printf("Player %d, enter your text:\n", players[i].player_id);
        fgets(players[i].input_text, MAX_TEXT, stdin);
        // Remove newline character if it exists
        players[i].input_text[strcspn(players[i].input_text, "\n")] = 0;

        // Create thread for summarizing text
        if (pthread_create(&threads[i], NULL, summarize_text, &players[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", players[i].player_id);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
        printf("%s\n", players[i].summary);
        free(players[i].input_text); // Free allocated memory for input text
    }

    return 0;
}