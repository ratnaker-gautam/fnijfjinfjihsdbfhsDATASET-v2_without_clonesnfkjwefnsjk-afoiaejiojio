//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 100
#define MAX_ITEMS 1000

typedef struct {
    int id;
    char name[32];
    int x;
    int y;
} player_t;

typedef struct {
    int id;
    char name[32];
    int x;
    int y;
} item_t;

typedef struct {
    int num_players;
    player_t players[MAX_PLAYERS];
    int num_items;
    item_t items[MAX_ITEMS];
    pthread_mutex_t lock;
} world_t;

world_t world;

void init_world() {
    world.num_players = 0;
    world.num_items = 0;
    pthread_mutex_init(&world.lock, NULL);
}

void destroy_world() {
    pthread_mutex_destroy(&world.lock);
}

int add_player(char *name, int x, int y) {
    pthread_mutex_lock(&world.lock);
    if (world.num_players >= MAX_PLAYERS) {
        pthread_mutex_unlock(&world.lock);
        return -1;
    }
    world.players[world.num_players].id = world.num_players;
    strcpy(world.players[world.num_players].name, name);
    world.players[world.num_players].x = x;
    world.players[world.num_players].y = y;
    world.num_players++;
    pthread_mutex_unlock(&world.lock);
    return 0;
}

int remove_player(int id) {
    pthread_mutex_lock(&world.lock);
    int i;
    for (i = 0; i < world.num_players; i++) {
        if (world.players[i].id == id) {
            world.num_players--;
            world.players[i] = world.players[world.num_players];
            pthread_mutex_unlock(&world.lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&world.lock);
    return -1;
}

int add_item(char *name, int x, int y) {
    pthread_mutex_lock(&world.lock);
    if (world.num_items >= MAX_ITEMS) {
        pthread_mutex_unlock(&world.lock);
        return -1;
    }
    world.items[world.num_items].id = world.num_items;
    strcpy(world.items[world.num_items].name, name);
    world.items[world.num_items].x = x;
    world.items[world.num_items].y = y;
    world.num_items++;
    pthread_mutex_unlock(&world.lock);
    return 0;
}

int remove_item(int id) {
    pthread_mutex_lock(&world.lock);
    int i;
    for (i = 0; i < world.num_items; i++) {
        if (world.items[i].id == id) {
            world.num_items--;
            world.items[i] = world.items[world.num_items];
            pthread_mutex_unlock(&world.lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&world.lock);
    return -1;
}

void *player_thread(void *arg) {
    int id = (int)arg;
    while (1) {
        // Do something...
    }
    return NULL;
}

int main() {
    init_world();

    // Create some players and items
    add_player("player1", 0, 0);
    add_player("player2", 100, 100);
    add_item("item1", 50, 50);
    add_item("item2", 150, 150);

    // Create some threads for the players
    pthread_t threads[MAX_PLAYERS];
    int i;
    for (i = 0; i < world.num_players; i++) {
        pthread_create(&threads[i], NULL, player_thread, (void *)world.players[i].id);
    }

    // Join the threads
    for (i = 0; i < world.num_players; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the world
    destroy_world();

    return 0;
}