//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 5
#define BUFFER_SIZE 256

// Structure to hold player data
typedef struct {
    int player_id;
    char input[BUFFER_SIZE];
    char result[BUFFER_SIZE];
} PlayerData;

// Function to convert decimal to binary
void* decimalToBinary(void* arg) {
    PlayerData* player = (PlayerData*) arg;
    int num = atoi(player->input);
    char binary[BUFFER_SIZE];
    int index = 0;

    // Convert the number to binary
    if (num == 0) {
        strcpy(binary, "0");
    } else {
        while (num > 0) {
            binary[index++] = (num % 2) + '0';
            num /= 2;
        }
        binary[index] = '\0';

        // Reverse the string to get final binary representation
        for (int j = 0; j < index / 2; j++) {
            char temp = binary[j];
            binary[j] = binary[index - j - 1];
            binary[index - j - 1] = temp;
        }
    }

    strcpy(player->result, binary);
    printf("Player %d converted %s to binary: %s\n", player->player_id, player->input, player->result);
    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS];
    PlayerData players[MAX_THREADS];
    int player_count = 0;
    
    printf("Welcome to the Multiplayer Binary Converter!\n");
    printf("Enter up to %d decimal numbers to convert to binary (enter 'exit' to finish):\n", MAX_THREADS);
    
    while (player_count < MAX_THREADS) {
        printf("Player %d, please enter a decimal number: ", player_count + 1);
        fgets(players[player_count].input, BUFFER_SIZE, stdin);
        players[player_count].input[strcspn(players[player_count].input, "\n")] = 0; // Remove newline

        if (strcmp(players[player_count].input, "exit") == 0) {
            break;
        }

        players[player_count].player_id = player_count + 1;

        // Create a thread for converting to binary
        if (pthread_create(&threads[player_count], NULL, decimalToBinary, (void*) &players[player_count]) != 0) {
            fprintf(stderr, "Error creating thread for Player %d\n", player_count + 1);
            exit(EXIT_FAILURE);
        }

        player_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All conversions complete! Thank you for playing!\n");
    return 0;
}