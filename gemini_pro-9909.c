//GEMINI-pro DATASET v1.0 Category: Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point pos;
    int score;
} player;

player players[NUM_THREADS];

pthread_mutex_t mutex;

void *player_thread(void *arg) {
    player *p = (player *)arg;

    while (1) {
        // Get the current position of the player
        pthread_mutex_lock(&mutex);
        point pos = p->pos;
        pthread_mutex_unlock(&mutex);

        // Move the player in a random direction
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        pos.x += dx;
        pos.y += dy;

        // Check if the player has collided with another player
        int collided = 0;
        for (int i = 0; i < NUM_THREADS; i++) {
            if (i != p - players) {
                point other_pos = players[i].pos;
                if (pos.x == other_pos.x && pos.y == other_pos.y) {
                    collided = 1;
                    break;
                }
            }
        }

        // If the player has collided with another player, reset their position and score
        if (collided) {
            pthread_mutex_lock(&mutex);
            p->pos.x = rand() % 10;
            p->pos.y = rand() % 10;
            p->score = 0;
            pthread_mutex_unlock(&mutex);
        }

        // Increment the player's score
        pthread_mutex_lock(&mutex);
        p->score++;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the player threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        players[i].pos.x = rand() % 10;
        players[i].pos.y = rand() % 10;
        players[i].score = 0;
        pthread_create(&threads[i], NULL, player_thread, &players[i]);
    }

    // Join the player threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}