//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 4
#define NUM_BAGGAGE_CLAIM_BELTS 3
#define MAX_WAIT_TIME 600

typedef struct {
  int id;
  char *origin;
  char *destination;
  time_t check_in_time;
} bag_t;

typedef struct {
  int id;
  bag_t *bag;
  time_t arrival_time;
} baggage_claim_event_t;

typedef struct {
  int id;
  pthread_t thread;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  bag_t *bags[NUM_BAGS];
  int num_bags;
} check_in_counter_t;

typedef struct {
  int id;
  pthread_t thread;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  baggage_claim_event_t *events[NUM_BAGS];
  int num_events;
} baggage_claim_belt_t;

check_in_counter_t check_in_counters[NUM_CHECK_IN_COUNTERS];
baggage_claim_belt_t baggage_claim_belts[NUM_BAGGAGE_CLAIM_BELTS];

void *check_in_counter_thread(void *arg) {
  check_in_counter_t *counter = (check_in_counter_t *)arg;

  while (1) {
    pthread_mutex_lock(&counter->mutex);
    while (counter->num_bags == 0) {
      pthread_cond_wait(&counter->cond, &counter->mutex);
    }

    bag_t *bag = counter->bags[counter->num_bags - 1];
    counter->num_bags--;

    bag->check_in_time = time(NULL);

    pthread_mutex_unlock(&counter->mutex);

    printf("Bag %d checked in at counter %d at %ld\n", bag->id, counter->id, bag->check_in_time);
  }

  return NULL;
}

void *baggage_claim_belt_thread(void *arg) {
  baggage_claim_belt_t *belt = (baggage_claim_belt_t *)arg;

  while (1) {
    pthread_mutex_lock(&belt->mutex);
    while (belt->num_events == 0) {
      pthread_cond_wait(&belt->cond, &belt->mutex);
    }

    baggage_claim_event_t *event = belt->events[belt->num_events - 1];
    belt->num_events--;

    time_t wait_time = time(NULL) - event->arrival_time;

    printf("Bag %d arrived at belt %d after %ld seconds\n", event->bag->id, belt->id, wait_time);

    pthread_mutex_unlock(&belt->mutex);
  }

  return NULL;
}

int main(int argc, char **argv) {
  srand(time(NULL));

  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    check_in_counters[i].id = i;
    pthread_mutex_init(&check_in_counters[i].mutex, NULL);
    pthread_cond_init(&check_in_counters[i].cond, NULL);
    pthread_create(&check_in_counters[i].thread, NULL, check_in_counter_thread, &check_in_counters[i]);
  }

  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    baggage_claim_belts[i].id = i;
    pthread_mutex_init(&baggage_claim_belts[i].mutex, NULL);
    pthread_cond_init(&baggage_claim_belts[i].cond, NULL);
    pthread_create(&baggage_claim_belts[i].thread, NULL, baggage_claim_belt_thread, &baggage_claim_belts[i]);
  }

  for (int i = 0; i < NUM_BAGS; i++) {
    bag_t *bag = malloc(sizeof(bag_t));
    bag->id = i;
    bag->origin = strdup("JFK");
    bag->destination = strdup("LAX");

    int check_in_counter_id = rand() % NUM_CHECK_IN_COUNTERS;
    pthread_mutex_lock(&check_in_counters[check_in_counter_id].mutex);
    check_in_counters[check_in_counter_id].bags[check_in_counters[check_in_counter_id].num_bags] = bag;
    check_in_counters[check_in_counter_id].num_bags++;
    pthread_cond_signal(&check_in_counters[check_in_counter_id].cond);
    pthread_mutex_unlock(&check_in_counters[check_in_counter_id].mutex);

    int baggage_claim_belt_id = rand() % NUM_BAGGAGE_CLAIM_BELTS;
    baggage_claim_event_t *event = malloc(sizeof(baggage_claim_event_t));
    event->id = i;
    event->bag = bag;
    event->arrival_time = bag->check_in_time + rand() % MAX_WAIT_TIME;

    pthread_mutex_lock(&baggage_claim_belts[baggage_claim_belt_id].mutex);
    baggage_claim_belts[baggage_claim_belt_id].events[baggage_claim_belts[baggage_claim_belt_id].num_events] = event;
    baggage_claim_belts[baggage_claim_belt_id].num_events++;
    pthread_cond_signal(&baggage_claim_belts[baggage_claim_belt_id].cond);
    pthread_mutex_unlock(&baggage_claim_belts[baggage_claim_belt_id].mutex);
  }

  for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
    pthread_join(check_in_counters[i].thread, NULL);
  }

  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    pthread_join(baggage_claim_belts[i].thread, NULL);
  }

  return 0;
}