//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Shared data structures
typedef struct {
  int id;
  int score;
} Player;

Player players[10];
int num_players;
pthread_mutex_t players_lock;

// Task function
void* task(void* arg) {
  Player* player = (Player*)arg;

  // Acquire the lock
  pthread_mutex_lock(&players_lock);

  // Update the player's score
  player->score += 10;

  // Release the lock
  pthread_mutex_unlock(&players_lock);

  return NULL;
}

int main() {
  // Initialize the shared data structures
  num_players = 10;
  for (int i = 0; i < num_players; i++) {
    players[i].id = i;
    players[i].score = 0;
  }
  pthread_mutex_init(&players_lock, NULL);

  // Create the threads
  pthread_t threads[num_players];
  for (int i = 0; i < num_players; i++) {
    pthread_create(&threads[i], NULL, task, &players[i]);
  }

  // Join the threads
  for (int i = 0; i < num_players; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the lock
  pthread_mutex_destroy(&players_lock);

  // Print the player's scores
  for (int i = 0; i < num_players; i++) {
    printf("Player %d: %d\n", players[i].id, players[i].score);
  }

  return 0;
}