//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sched.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 50

typedef struct {
  int fd;
  char *buf;
  size_t len;
} event_t;

typedef struct {
  int player_id;
  int card;
  int line;
  int column;
} bingo_event_t;

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static event_t events[MAX_PLAYERS];

static void *player_thread(void *arg) {
  int player_id = (int)arg;
  int fd = events[player_id].fd;
  char *buf = events[player_id].buf;
  size_t len = events[player_id].len;

  while (1) {
    pthread_mutex_lock(&mutex);
    while (events[player_id].len == 0) {
      pthread_cond_wait(&cond, &mutex);
    }
    memcpy(buf, events[player_id].buf, events[player_id].len);
    len = events[player_id].len;
    events[player_id].len = 0;
    pthread_mutex_unlock(&mutex);

    // Process the event
    bingo_event_t *event = (bingo_event_t *)buf;
    printf("Player %d: %d %d %d %d\n", event->player_id, event->card, event->line, event->column);
  }

  return NULL;
}

static void bingo_init() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    events[i].fd = -1;
    events[i].buf = NULL;
    events[i].len = 0;
  }
}

static void bingo_cleanup() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    if (events[i].fd != -1) {
      close(events[i].fd);
    }
    free(events[i].buf);
  }
}

static void bingo_post_event(int player_id, bingo_event_t *event) {
  pthread_mutex_lock(&mutex);
  events[player_id].buf = (char *)event;
  events[player_id].len = sizeof(bingo_event_t);
  pthread_cond_signal(&cond);
  pthread_mutex_unlock(&mutex);
}

static void bingo_generate_card(int player_id) {
  int card[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card[i][j] = rand() % 100;
    }
  }

  bingo_event_t event;
  event.player_id = player_id;
  event.card = rand() % 50;
  event.line = rand() % 5;
  event.column = rand() % 5;

  bingo_post_event(player_id, &event);
}

static void bingo_run() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    pthread_t thread;
    pthread_create(&thread, NULL, player_thread, (void *)i);
  }

  while (1) {
    // Generate a random card
    bingo_generate_card(rand() % MAX_PLAYERS);

    // Sleep for a random amount of time
    usleep(rand() % 100000);
  }
}

int main() {
  bingo_init();
  bingo_run();
  bingo_cleanup();

  return 0;
}