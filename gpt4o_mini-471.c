//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char name[50];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int player_count;
    pthread_mutex_t lock;
} Game;

Game game;

void* player_action(void* arg) {
    Player* player = (Player*)arg;
    
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3);  // Simulate random gameplay time
        
        // Lock the game state for updating
        pthread_mutex_lock(&game.lock);
        player->score += (rand() % 10 + 1); // Random score increase
        printf("%s scored! Current score: %d\n", player->name, player->score);
        pthread_mutex_unlock(&game.lock);
    }
    
    return NULL;
}

void init_game() {
    game.player_count = 0;
    pthread_mutex_init(&game.lock, NULL);
}

void cleanup_game() {
    pthread_mutex_destroy(&game.lock);
}

void add_player(const char* name) {
    if (game.player_count < MAX_PLAYERS) {
        strcpy(game.players[game.player_count].name, name);
        game.players[game.player_count].score = 0;
        game.player_count++;
    } else {
        printf("Maximum player count reached!\n");
    }
}

void display_scores() {
    printf("\nCurrent Scores:\n");
    for (int i = 0; i < game.player_count; i++) {
        printf("%s: %d\n", game.players[i].name, game.players[i].score);
    }
}

int main() {
    srand(time(NULL));
    init_game();
    
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");
    add_player("Diana");

    pthread_t threads[MAX_PLAYERS];

    // Create threads for each player
    for (int i = 0; i < game.player_count; i++) {
        if (pthread_create(&threads[i], NULL, player_action, &game.players[i]) != 0) {
            fprintf(stderr, "Error creating thread for player %s\n", game.players[i].name);
            cleanup_game();
            return 1;
        }
    }

    // Join threads
    for (int i = 0; i < game.player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final scores
    display_scores();
    cleanup_game();

    return 0;
}