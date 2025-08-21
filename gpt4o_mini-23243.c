//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define BUFFER_SIZE 256

// Structure to hold player data and checksum
typedef struct {
    int player_id;
    char data[BUFFER_SIZE];
    unsigned int checksum;
} Player;

// Function to calculate the checksum of a given string
unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;
    while (*data) {
        checksum += (unsigned char)(*data++);
    }
    return checksum;
}

// Function for each player thread
void *player_thread(void *arg) {
    Player *player = (Player *)arg;

    // Simulate data submission
    printf("Player %d, enter your data: ", player->player_id);
    fgets(player->data, BUFFER_SIZE, stdin);
    // Remove newline character if present
    player->data[strcspn(player->data, "\n")] = 0;

    // Calculate and store the checksum
    player->checksum = calculate_checksum(player->data);
    printf("Player %d submitted data: \"%s\", Checksum: %u\n", player->player_id, player->data, player->checksum);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    Player players[MAX_PLAYERS];
    int i;

    printf("Welcome to the Multiplayer Checksum Calculator Game!\n");
    printf("There are %d players competing to submit their data.\n\n", MAX_PLAYERS);

    // Create threads for each player
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        if (pthread_create(&threads[i], NULL, player_thread, &players[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final results
    printf("\nFinal Results:\n");
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d submitted data: \"%s\", Checksum: %u\n", players[i].player_id, players[i].data, players[i].checksum);
    }

    printf("\nThank you for playing!\n");
    return 0;
}