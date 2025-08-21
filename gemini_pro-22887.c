//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 10
#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
  int id;
  char name[32];
  int x, y;
  int score;
} player_t;

typedef struct {
  int type;
  int player_id;
  char message[MAX_EVENT_SIZE];
} event_t;

sem_t mutex;
player_t players[MAX_PLAYERS];
event_t events[MAX_EVENTS];
int num_players = 0;
int num_events = 0;

void add_player(player_t *player) {
  sem_wait(&mutex);
  if (num_players < MAX_PLAYERS) {
    players[num_players++] = *player;
  }
  sem_post(&mutex);
}

void remove_player(int player_id) {
  sem_wait(&mutex);
  for (int i = 0; i < num_players; i++) {
    if (players[i].id == player_id) {
      memmove(&players[i], &players[i + 1], (num_players - i - 1) * sizeof(player_t));
      num_players--;
      break;
    }
  }
  sem_post(&mutex);
}

void add_event(event_t *event) {
  sem_wait(&mutex);
  if (num_events < MAX_EVENTS) {
    events[num_events++] = *event;
  }
  sem_post(&mutex);
}

void *player_thread(void *arg) {
  player_t *player = (player_t *)arg;

  while (1) {
    // Simulate player movement
    player->x += rand() % 10 - 5;
    player->y += rand() % 10 - 5;

    // Log player movement event
    event_t event;
    event.type = 0;
    event.player_id = player->id;
    snprintf(event.message, MAX_EVENT_SIZE, "Player %s moved to (%d, %d)", player->name, player->x, player->y);
    add_event(&event);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

int main() {
  // Initialize mutex
  sem_init(&mutex, 0, 1);

  // Create players
  for (int i = 0; i < MAX_PLAYERS; i++) {
    player_t player;
    player.id = i;
    snprintf(player.name, 32, "Player %d", i);
    player.x = rand() % 100;
    player.y = rand() % 100;
    player.score = 0;
    add_player(&player);
  }

  // Create player threads
  pthread_t threads[MAX_PLAYERS];
  for (int i = 0; i < MAX_PLAYERS; i++) {
    pthread_create(&threads[i], NULL, player_thread, &players[i]);
  }

  // Main game loop
  while (1) {
    // Log game events
    for (int i = 0; i < num_events; i++) {
      printf("%s\n", events[i].message);
    }

    // Clear events
    num_events = 0;

    // Sleep for a second
    sleep(1);
  }

  // Join player threads
  for (int i = 0; i < MAX_PLAYERS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy mutex
  sem_destroy(&mutex);

  return 0;
}