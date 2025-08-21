//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAP_SIZE 10
#define UPDATE_INTERVAL 1

typedef struct {
    int id;
    int x;
    int y;
    char name[20];
    int destination_x;
    int destination_y;
    int active;
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t player_lock;

void* navigate(void* arg) {
    Player* player = (Player*)arg;

    while (player->active) {
        // Move towards the destination
        if (player->x < player->destination_x) player->x++;
        else if (player->x > player->destination_x) player->x--;

        if (player->y < player->destination_y) player->y++;
        else if (player->y > player->destination_y) player->y--;

        // Sleep to simulate time taken to move
        sleep(UPDATE_INTERVAL);
    }

    return NULL;
}

void print_map() {
    char map[MAP_SIZE][MAP_SIZE] = { '.' };

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].active) {
            map[players[i].y][players[i].x] = players[i].id + 'A'; // Using letters for players A, B, C...
        }
    }

    printf("\nCurrent Map:\n");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void initialize_player(Player* player, int id) {
    player->id = id;
    player->x = rand() % MAP_SIZE;
    player->y = rand() % MAP_SIZE;
    snprintf(player->name, sizeof(player->name), "Player_%d", id);
    player->destination_x = rand() % MAP_SIZE;
    player->destination_y = rand() % MAP_SIZE;
    player->active = 1;
}

int main() {
    srand(time(NULL));
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&player_lock, NULL);

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        initialize_player(&players[i], i);
        pthread_create(&threads[i], NULL, navigate, (void*)&players[i]);
    }

    // Main loop
    while (1) {
        pthread_mutex_lock(&player_lock);
        print_map();
        pthread_mutex_unlock(&player_lock);

        // Check if players finished navigating
        int all_finished = 1;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].active) {
                all_finished &= (players[i].x == players[i].destination_x && players[i].y == players[i].destination_y);
            }
        }

        if (all_finished) {
            printf("\nAll players have reached their destinations. Exiting...\n");
            break;
        }

        sleep(UPDATE_INTERVAL);
    }

    // Cleanup
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].active = 0;
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&player_lock);
    return 0;
}