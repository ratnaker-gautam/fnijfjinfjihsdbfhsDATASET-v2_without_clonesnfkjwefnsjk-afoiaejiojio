//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 4
#define MAX_ROOMS 10

typedef struct {
    char name[32];
    int room_id;
} player_t;

typedef struct {
    int id;
    int num_players;
    player_t players[MAX_PLAYERS];
} room_t;

room_t rooms[MAX_ROOMS];
sem_t room_locks[MAX_ROOMS];
pthread_mutex_t player_list_lock;

void init_hotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i;
        rooms[i].num_players = 0;
        sem_init(&room_locks[i], 0, 1);
    }
    pthread_mutex_init(&player_list_lock, NULL);
}

void join_room(player_t* player, int room_id) {
    sem_wait(&room_locks[room_id]);
    pthread_mutex_lock(&player_list_lock);
    rooms[room_id].players[rooms[room_id].num_players++] = *player;
    pthread_mutex_unlock(&player_list_lock);
    sem_post(&room_locks[room_id]);
}

void leave_room(player_t* player, int room_id) {
    sem_wait(&room_locks[room_id]);
    pthread_mutex_lock(&player_list_lock);
    for (int i = 0; i < rooms[room_id].num_players; i++) {
        if (strcmp(rooms[room_id].players[i].name, player->name) == 0) {
            rooms[room_id].players[i] = rooms[room_id].players[rooms[room_id].num_players - 1];
            rooms[room_id].num_players--;
            break;
        }
    }
    pthread_mutex_unlock(&player_list_lock);
    sem_post(&room_locks[room_id]);
}

void list_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sem_wait(&room_locks[i]);
        printf("Room %d: ", rooms[i].id);
        for (int j = 0; j < rooms[i].num_players; j++) {
            printf("%s ", rooms[i].players[j].name);
        }
        printf("\n");
        sem_post(&room_locks[i]);
    }
}

int main() {
    init_hotel();

    player_t players[MAX_PLAYERS];
    strcpy(players[0].name, "Alice");
    strcpy(players[1].name, "Bob");
    strcpy(players[2].name, "Charlie");
    strcpy(players[3].name, "Dave");

    join_room(&players[0], 0);
    join_room(&players[1], 1);
    join_room(&players[2], 0);
    join_room(&players[3], 1);

    list_rooms();

    leave_room(&players[1], 1);
    join_room(&players[1], 0);

    list_rooms();

    return 0;
}