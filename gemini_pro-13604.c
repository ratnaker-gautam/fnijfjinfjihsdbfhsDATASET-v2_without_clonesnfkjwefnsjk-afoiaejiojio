//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    int id;
    char name[32];
    char message[MAX_MESSAGE_LENGTH];
    int message_length;
    pthread_mutex_t mutex;
} player_t;

player_t players[MAX_PLAYERS];
int num_players = 0;

void add_player(int id, char *name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Error: maximum number of players reached\n");
        return;
    }

    players[num_players].id = id;
    strcpy(players[num_players].name, name);
    players[num_players].message_length = 0;
    pthread_mutex_init(&players[num_players].mutex, NULL);
    num_players++;
}

void remove_player(int id) {
    int i;

    for (i = 0; i < num_players; i++) {
        if (players[i].id == id) {
            pthread_mutex_destroy(&players[i].mutex);
            num_players--;

            for (; i < num_players; i++) {
                players[i] = players[i + 1];
            }

            break;
        }
    }
}

void send_message(int id, char *message) {
    int i;

    pthread_mutex_lock(&players[id].mutex);

    strncpy(players[id].message, message, MAX_MESSAGE_LENGTH - 1);
    players[id].message_length = strlen(message);

    pthread_mutex_unlock(&players[id].mutex);

    for (i = 0; i < num_players; i++) {
        if (i != id) {
            pthread_mutex_lock(&players[i].mutex);

            printf("%s: %s\n", players[id].name, players[id].message);

            pthread_mutex_unlock(&players[i].mutex);
        }
    }
}

void *player_thread(void *arg) {
    int id = *(int *)arg;
    char buffer[MAX_MESSAGE_LENGTH];

    while (1) {
        pthread_mutex_lock(&players[id].mutex);

        if (players[id].message_length > 0) {
            strcpy(buffer, players[id].message);
            players[id].message_length = 0;

            pthread_mutex_unlock(&players[id].mutex);

            printf("%s: %s\n", players[id].name, buffer);
        } else {
            pthread_mutex_unlock(&players[id].mutex);

            sleep(1);
        }
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_PLAYERS];
    int ids[MAX_PLAYERS];

    add_player(0, "Player 1");
    add_player(1, "Player 2");
    add_player(2, "Player 3");
    add_player(3, "Player 4");

    for (i = 0; i < num_players; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, player_thread, &ids[i]);
    }

    while (1) {
        char buffer[MAX_MESSAGE_LENGTH];

        printf("> ");
        fgets(buffer, MAX_MESSAGE_LENGTH, stdin);

        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }

        send_message(0, buffer);
    }

    for (i = 0; i < num_players; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_players; i++) {
        remove_player(i);
    }

    return 0;
}