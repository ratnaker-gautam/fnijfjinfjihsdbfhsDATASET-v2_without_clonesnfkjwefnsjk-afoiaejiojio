//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define BUFFER_SIZE 256
#define METADATA_SIZE 20

typedef struct {
    int player_id;
    char metadata[BUFFER_SIZE];
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int player_count;
    pthread_mutex_t lock;
} GameData;

void* player_action(void* arg) {
    GameData* game_data = (GameData*)arg;
    Player* player = &game_data->players[game_data->player_count - 1];

    // Simulate player collecting metadata
    sprintf(player->metadata, "Metadata from player %d", player->player_id);
    
    // Lock for thread-safe access
    pthread_mutex_lock(&game_data->lock);
    
    printf("Player %d collected: %s\n", player->player_id, player->metadata);
    
    pthread_mutex_unlock(&game_data->lock);
    
    return NULL;
}

void* game_manager(void* arg) {
    GameData* game_data = (GameData*)arg;

    while (1) {
        pthread_mutex_lock(&game_data->lock);
        if (game_data->player_count >= MAX_PLAYERS) {
            printf("All players have joined! Game starting...\n");
            for (int i = 0; i < game_data->player_count; i++) {
                printf("Player %d metadata: %s\n", game_data->players[i].player_id, game_data->players[i].metadata);
            }
            pthread_mutex_unlock(&game_data->lock);
            break;
        }
        pthread_mutex_unlock(&game_data->lock);
        sleep(1);
    }

    return NULL;
}

int main() {
    GameData game_data;
    game_data.player_count = 0;
    pthread_mutex_init(&game_data.lock, NULL);
    
    pthread_t players[MAX_PLAYERS];
    pthread_t manager;

    // Create game manager thread
    pthread_create(&manager, NULL, game_manager, &game_data);

    // Simulate players joining the game
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_mutex_lock(&game_data.lock);
        game_data.players[game_data.player_count].player_id = i + 1;
        game_data.player_count++;
        pthread_mutex_unlock(&game_data.lock);
        
        // Create a player thread
        pthread_create(&players[i], NULL, player_action, &game_data);
        
        // Simulate time delay for next player joining
        usleep(300000);  // 0.3 seconds
    }

    // Wait for all players to finish
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Wait for the manager thread to finish
    pthread_join(manager, NULL);
    
    pthread_mutex_destroy(&game_data.lock);
    
    printf("Game Over! Thanks for playing!\n");
    
    return 0;
}