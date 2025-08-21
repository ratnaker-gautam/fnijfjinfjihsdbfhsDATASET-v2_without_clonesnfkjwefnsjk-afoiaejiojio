//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_METADATA_SIZE 1024
#define MAX_MESSAGE_SIZE 4096

// Player structure
typedef struct player {
    int id;
    char name[64];
    int score;
    char metadata[MAX_METADATA_SIZE];
} player_t;

// Game state
typedef struct game_state {
    player_t players[MAX_PLAYERS];
    int num_players;
    int current_player;
    char message[MAX_MESSAGE_SIZE];
} game_state_t;

// Mutex for game state
pthread_mutex_t game_state_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to send a message to all players
void send_message(game_state_t *game_state, char *message) {
    for (int i = 0; i < game_state->num_players; i++) {
        printf("Sending message to player %d: %s\n", game_state->players[i].id, message);
    }
}

// Function to receive metadata from a player
void receive_metadata(game_state_t *game_state, player_t *player) {
    pthread_mutex_lock(&game_state_mutex);
    
    // Update player metadata
    strcpy(player->metadata, game_state->message);
    
    // Set current player to next player
    game_state->current_player = (game_state->current_player + 1) % game_state->num_players;
    
    // Send message to all players
    send_message(game_state, "Player updated metadata.");
    
    pthread_mutex_unlock(&game_state_mutex);
}

// Function to play the game
void play_game(game_state_t *game_state) {
    while (1) {
        // Get current player
        player_t *player = &game_state->players[game_state->current_player];
        
        // Display player metadata
        printf("Player %d: %s\n", player->id, player->metadata);
        
        // Receive metadata from player
        receive_metadata(game_state, player);
    }
}

// Main function
int main() {
    // Create game state
    game_state_t game_state;
    game_state.num_players = 0;
    game_state.current_player = 0;
    
    // Add players to game
    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t player;
        
        player.id = i + 1;
        sprintf(player.name, "Player %d", i + 1);
        player.score = 0;
        strcpy(player.metadata, "");
        
        game_state.players[i] = player;
        game_state.num_players++;
    }
    
    // Play the game
    play_game(&game_state);
    
    return 0;
}