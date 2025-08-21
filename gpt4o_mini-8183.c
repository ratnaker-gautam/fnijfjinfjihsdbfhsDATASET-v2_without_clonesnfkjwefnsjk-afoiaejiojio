//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 5
#define MAX_TASKS 10
#define TASK_LENGTH 50

typedef struct {
    int player_id;
    char tasks[MAX_TASKS][TASK_LENGTH];
    int task_count;
    pthread_mutex_t lock;
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t scheduler_lock;

void* schedule_task(void* arg) {
    Player* player = (Player*)arg;

    for (int i = 0; i < MAX_TASKS; i++) {
        sleep(rand() % 3 + 1); // Random delay to simulate task generation
        
        // Simulating task generation
        char task[TASK_LENGTH];
        snprintf(task, TASK_LENGTH, "Task %d by Player %d", i + 1, player->player_id);

        pthread_mutex_lock(&(player->lock));
        if (player->task_count < MAX_TASKS) {
            strcpy(player->tasks[player->task_count], task);
            player->task_count++;
            printf("Player %d scheduled: %s\n", player->player_id, task);
        }
        pthread_mutex_unlock(&(player->lock));
    }

    return NULL;
}

void display_tasks() {
    while (1) {
        sleep(5); // Display every 5 seconds
        printf("\nCurrent Scheduled Tasks:\n");

        for (int i = 0; i < MAX_PLAYERS; i++) {
            pthread_mutex_lock(&(players[i].lock));
            printf("Player %d Tasks:\n", players[i].player_id);
            for (int j = 0; j < players[i].task_count; j++) {
                printf(" - %s\n", players[i].tasks[j]);
            }
            pthread_mutex_unlock(&(players[i].lock));
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    pthread_t player_threads[MAX_PLAYERS];
    pthread_t display_thread;

    // Initialize players and mutexes
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        players[i].task_count = 0;
        pthread_mutex_init(&(players[i].lock), NULL);
    }
    pthread_mutex_init(&scheduler_lock, NULL);
    
    // Create threads for each player
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, schedule_task, (void*)&players[i]);
    }

    // Create a thread to display tasks
    pthread_create(&display_thread, NULL, (void*)display_tasks, NULL);

    // Wait for player threads to finish (this will not happen in this simulation)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Cleanup (this code will never be reached in this simple example)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_mutex_destroy(&(players[i].lock));
    }
    pthread_mutex_destroy(&scheduler_lock);

    return 0;
}