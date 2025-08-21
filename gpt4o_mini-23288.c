//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define BUFFER_SIZE 256

typedef struct {
    int player_id;
    char input[BUFFER_SIZE];
    char hex_output[BUFFER_SIZE];
} Player;

void* convert_to_hex(void* arg) {
    Player* player = (Player*)arg;

    // Convert the input string to an integer
    int decimal_value = atoi(player->input);

    // Convert to hexadecimal and store in hex_output
    sprintf(player->hex_output, "%X", decimal_value);
    
    // Output the result
    printf("Player %d converted %d to hexadecimal: %s\n", player->player_id, decimal_value, player->hex_output);

    return NULL;
}

int main() {
    Player players[MAX_PLAYERS];
    pthread_t threads[MAX_PLAYERS];

    printf("Welcome to the Multiplayer Hexadecimal Converter!\n");
    
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter a decimal number for Player %d: ", i + 1);
        fgets(players[i].input, BUFFER_SIZE, stdin);
        
        // Remove newline character from input
        size_t len = strlen(players[i].input);
        if (len > 0 && players[i].input[len - 1] == '\n') {
            players[i].input[len - 1] = '\0';
        }

        players[i].player_id = i + 1;

        // Create a thread for each player to convert their number
        if (pthread_create(&threads[i], NULL, convert_to_hex, (void*)&players[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have completed their conversions.\n");
    return 0;
}