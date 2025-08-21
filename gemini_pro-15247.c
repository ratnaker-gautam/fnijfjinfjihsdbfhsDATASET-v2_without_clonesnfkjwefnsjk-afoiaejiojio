//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define T_GREEN 10
#define T_YELLOW 3
#define T_RED 15

typedef enum {
  STATE_GREEN,
  STATE_YELLOW,
  STATE_RED,
  STATE_OFF
} state_t;

typedef struct {
  state_t state;
  uint8_t red;
  uint8_t yellow;
  uint8_t green;
} light_t;

typedef struct {
  light_t north_south;
  light_t east_west;
} intersection_t;

intersection_t intersection;

pthread_t north_south_thread;
pthread_t east_west_thread;

pthread_mutex_t lock;

void *north_south_traffic_light(void *arg) {
  while (1) {
    pthread_mutex_lock(&lock);

    switch (intersection.north_south.state) {
    case STATE_GREEN:
      sleep(T_GREEN);
      intersection.north_south.state = STATE_YELLOW;
      intersection.north_south.green = 0;
      intersection.north_south.yellow = 1;
      break;
    case STATE_YELLOW:
      sleep(T_YELLOW);
      intersection.north_south.state = STATE_RED;
      intersection.north_south.yellow = 0;
      intersection.north_south.red = 1;
      break;
    case STATE_RED:
      sleep(T_RED);
      intersection.north_south.state = STATE_GREEN;
      intersection.north_south.red = 0;
      intersection.north_south.green = 1;
      break;
    default:
      break;
    }

    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

void *east_west_traffic_light(void *arg) {
  while (1) {
    pthread_mutex_lock(&lock);

    switch (intersection.east_west.state) {
    case STATE_GREEN:
      sleep(T_GREEN);
      intersection.east_west.state = STATE_YELLOW;
      intersection.east_west.green = 0;
      intersection.east_west.yellow = 1;
      break;
    case STATE_YELLOW:
      sleep(T_YELLOW);
      intersection.east_west.state = STATE_RED;
      intersection.east_west.yellow = 0;
      intersection.east_west.red = 1;
      break;
    case STATE_RED:
      sleep(T_RED);
      intersection.east_west.state = STATE_GREEN;
      intersection.east_west.red = 0;
      intersection.east_west.green = 1;
      break;
    default:
      break;
    }

    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

void interrupt_handler(int signum) {
  pthread_cancel(north_south_thread);
  pthread_cancel(east_west_thread);
  pthread_join(north_south_thread, NULL);
  pthread_join(east_west_thread, NULL);
  pthread_mutex_destroy(&lock);
  exit(0);
}

int main(void) {
  intersection.north_south.state = STATE_GREEN;
  intersection.north_south.red = 0;
  intersection.north_south.yellow = 0;
  intersection.north_south.green = 1;
  intersection.east_west.state = STATE_RED;
  intersection.east_west.red = 1;
  intersection.east_west.yellow = 0;
  intersection.east_west.green = 0;

  pthread_mutex_init(&lock, NULL);

  pthread_create(&north_south_thread, NULL, north_south_traffic_light, NULL);
  pthread_create(&east_west_thread, NULL, east_west_traffic_light, NULL);

  signal(SIGINT, interrupt_handler);

  while (1) {
    printf("North-South: %s, East-West: %s\n",
           intersection.north_south.state == STATE_GREEN ? "Green" : (intersection.north_south.state == STATE_YELLOW ? "Yellow" : "Red"),
           intersection.east_west.state == STATE_GREEN ? "Green" : (intersection.east_west.state == STATE_YELLOW ? "Yellow" : "Red"));
    sleep(1);
  }

  return 0;
}