//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAP_SIZE 10

typedef struct {
    int id;
    int x, y;
    int destination_x, destination_y;
    int is_active;
} Player;

char map[MAP_SIZE][MAP_SIZE];
Player players[MAX_PLAYERS];
pthread_mutex_t lock;

void initialize_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            map[i][j] = '.';
        }
    }
}

void print_map() {
    printf("\nCurrent Map:\n");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void *navigate(void *arg) {
    Player *player = (Player *)arg;
    while (player->is_active) {
        pthread_mutex_lock(&lock);
        if (player->x < player->destination_x) player->x++;
        else if (player->x > player->destination_x) player->x--;

        if (player->y < player->destination_y) player->y++;
        else if (player->y > player->destination_y) player->y--;

        if (player->x == player->destination_x && player->y == player->destination_y) {
            printf("Player %d reached the destination (%d, %d)!\n", player->id, player->destination_x, player->destination_y);
            player->is_active = 0; // Mark player as inactive
        }
        map[player->x][player->y] = 'P'; // Mark current position
        
        // Print current state
        print_map();
        pthread_mutex_unlock(&lock);
        usleep(500000); // Sleep for half a second
    }
    return NULL;
}

void take_input(Player *player) {
    printf("Player %d, enter your destination (x,y): ", player->id);
    scanf("%d,%d", &player->destination_x, &player->destination_y);

    if (player->destination_x >= MAP_SIZE || player->destination_y >= MAP_SIZE || 
        player->destination_x < 0 || player->destination_y < 0) {
        printf("Invalid destination, please enter coordinates within the map size (0-%d).\n", MAP_SIZE - 1);
        take_input(player);
    }
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);
    initialize_map();

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i + 1;
        players[i].x = rand() % MAP_SIZE;
        players[i].y = rand() % MAP_SIZE;
        players[i].destination_x = rand() % MAP_SIZE;
        players[i].destination_y = rand() % MAP_SIZE;
        players[i].is_active = 1;
        map[players[i].x][players[i].y] = 'P'; // Mark initial position
    }

    // Print initial map
    print_map();

    // Create threads for navigation
    pthread_t threads[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        take_input(&players[i]); // Take destination input
        pthread_create(&threads[i], NULL, navigate, (void *)&players[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("All players have reached their destinations!\n");
    return 0;
}