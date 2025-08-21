//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define GRID_SIZE 10
#define NUM_PLAYERS 2

typedef struct {
    int id;
    int x, y;
} Player;

Player players[NUM_PLAYERS];
pthread_mutex_t lock;

void *move_player(void *arg) {
    Player *player = (Player *)arg;

    while (1) {
        // Move player in a random direction
        pthread_mutex_lock(&lock);
        int direction = rand() % 4; // 0=up, 1=down, 2=left, 3=right
        switch (direction) {
            case 0: // up
                if (player->y > 0) player->y--;
                break;
            case 1: // down
                if (player->y < GRID_SIZE - 1) player->y++;
                break;
            case 2: // left
                if (player->x > 0) player->x--;
                break;
            case 3: // right
                if (player->x < GRID_SIZE - 1) player->x++;
                break;
        }
        pthread_mutex_unlock(&lock);

        usleep(500000); // Sleep for 0.5 seconds
    }
}

void display_grid() {
    while (1) {
        pthread_mutex_lock(&lock);
        system("clear"); // For Linux, clear the terminal

        // Print grid
        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                int found = 0;
                for (int i = 0; i < NUM_PLAYERS; i++) {
                    if (players[i].x == x && players[i].y == y) {
                        printf("%d ", players[i].id + 1);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf(". ");
                }
            }
            printf("\n");
        }
        pthread_mutex_unlock(&lock);
        usleep(500000); // Update display every 0.5 seconds
    }
}

int main() {
    srand(time(NULL));
    
    pthread_mutex_init(&lock, NULL);
    
    // Initialize player positions
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].id = i;
        players[i].x = rand() % GRID_SIZE;
        players[i].y = rand() % GRID_SIZE;
    }

    // Create player movement threads
    pthread_t threads[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, move_player, (void *)&players[i]);
    }

    // Start display grid method
    display_grid();

    // Join player threads (not reachable in this infinite loop but for completeness)
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}