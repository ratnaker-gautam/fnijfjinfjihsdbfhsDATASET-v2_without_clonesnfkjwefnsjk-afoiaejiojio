//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define MAX_QUEUES 100

typedef struct {
  int state;
  int time;
} TrafficLight;

typedef struct {
  int direction;
  int size;
  TrafficLight *tl;
} Queue;

Queue queues[MAX_QUEUES];
int num_queues = 0;

void add_queue(int direction, int size, TrafficLight *tl) {
  queues[num_queues].direction = direction;
  queues[num_queues].size = size;
  queues[num_queues].tl = tl;
  num_queues++;
}

bool is_queue_empty(Queue *q) {
  return q->size == 0;
}

int get_random_time() {
  return (rand() % 5) + 1;
}

void run_simulation() {
  while (true) {
    for (int i = 0; i < num_queues; i++) {
      Queue *q = &queues[i];
      if (!is_queue_empty(q)) {
        switch (q->tl->state) {
          case GREEN:
            if (q->size > 0) {
              q->size--;
              q->tl->time = get_random_time();
            } else {
              q->tl->state = YELLOW;
              q->tl->time = 5;
            }
            break;
          case YELLOW:
            if (q->tl->time > 0) {
              q->tl->time--;
            } else {
              q->tl->state = RED;
              q->tl->time = get_random_time();
            }
            break;
          case RED:
            if (q->tl->time > 0) {
              q->tl->time--;
            } else {
              q->tl->state = GREEN;
              q->tl->time = get_random_time();
            }
            break;
        }
      }
    }
  }
}

int main() {
  // Create a random seed
  srand(time(NULL));

  // Create the traffic lights
  TrafficLight tl1 = {GREEN, 5};
  TrafficLight tl2 = {RED, 5};
  TrafficLight tl3 = {RED, 5};
  TrafficLight tl4 = {RED, 5};

  // Create the queues
  add_queue(1, 5, &tl1);
  add_queue(2, 5, &tl2);
  add_queue(3, 5, &tl3);
  add_queue(4, 5, &tl4);

  // Run the simulation
  run_simulation();

  return 0;
}