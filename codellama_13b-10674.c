//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE_COUNT 100
#define MAX_BAGGAGE_WEIGHT 50

typedef struct {
  int id;
  int weight;
} Baggage;

typedef struct {
  Baggage baggage[MAX_BAGGAGE_COUNT];
  int count;
} BaggageQueue;

void initBaggageQueue(BaggageQueue* queue) {
  queue->count = 0;
  for (int i = 0; i < MAX_BAGGAGE_COUNT; i++) {
    queue->baggage[i].id = i + 1;
    queue->baggage[i].weight = 0;
  }
}

void addBaggage(BaggageQueue* queue, int id, int weight) {
  if (queue->count < MAX_BAGGAGE_COUNT) {
    queue->baggage[queue->count].id = id;
    queue->baggage[queue->count].weight = weight;
    queue->count++;
  }
}

int getBaggageWeight(BaggageQueue* queue, int id) {
  for (int i = 0; i < queue->count; i++) {
    if (queue->baggage[i].id == id) {
      return queue->baggage[i].weight;
    }
  }
  return -1;
}

void printBaggageQueue(BaggageQueue* queue) {
  printf("Baggage Queue:\n");
  for (int i = 0; i < queue->count; i++) {
    printf("  Baggage %d: weight = %d\n", queue->baggage[i].id, queue->baggage[i].weight);
  }
}

int main() {
  BaggageQueue queue;
  initBaggageQueue(&queue);

  int id, weight;
  while (scanf("%d %d", &id, &weight) == 2) {
    addBaggage(&queue, id, weight);
  }

  printBaggageQueue(&queue);

  return 0;
}