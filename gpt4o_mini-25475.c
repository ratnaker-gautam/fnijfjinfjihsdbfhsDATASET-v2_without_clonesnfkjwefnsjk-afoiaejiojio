//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 100
#define FLIGHT_COUNT 3
#define BAGGAGE_HANDLER_COUNT 2

typedef struct {
    char flightId[10];
    char baggageId[10];
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int front;
    int rear;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Queue;

Queue baggageQueue;

void initQueue(Queue* q) {
    q->front = q->rear = 0;
    q->count = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->cond, NULL);
}

int isFull(Queue* q) {
    return q->count == MAX_BAGS;
}

int isEmpty(Queue* q) {
    return q->count == 0;
}

void enqueue(Queue* q, Baggage baggage) {
    pthread_mutex_lock(&q->mutex);
    while (isFull(q)) {
        pthread_cond_wait(&q->cond, &q->mutex);
    }
    q->bags[q->rear] = baggage;
    q->rear = (q->rear + 1) % MAX_BAGS;
    q->count++;
    pthread_cond_signal(&q->cond);
    pthread_mutex_unlock(&q->mutex);
}

Baggage dequeue(Queue* q) {
    Baggage baggage;
    pthread_mutex_lock(&q->mutex);
    while (isEmpty(q)) {
        pthread_cond_wait(&q->cond, &q->mutex);
    }
    baggage = q->bags[q->front];
    q->front = (q->front + 1) % MAX_BAGS;
    q->count--;
    pthread_cond_signal(&q->cond);
    pthread_mutex_unlock(&q->mutex);
    return baggage;
}

void* baggageHandler(void* arg) {
    while (1) {
        Baggage baggage = dequeue(&baggageQueue);
        printf("Baggage Handler %ld processed bag %s for flight %s\n",
               pthread_self(), baggage.baggageId, baggage.flightId);
        sleep(1); // Simulate time taken to handle baggage
    }
    return NULL;
}

void addBaggage(const char* flightId, const char* baggageId) {
    Baggage baggage;
    strcpy(baggage.flightId, flightId);
    strcpy(baggage.baggageId, baggageId);
    printf("Adding bag %s for flight %s\n", baggageId, flightId);
    enqueue(&baggageQueue, baggage);
}

int main() {
    pthread_t handlers[BAGGAGE_HANDLER_COUNT];

    initQueue(&baggageQueue);

    for (int i = 0; i < BAGGAGE_HANDLER_COUNT; i++) {
        pthread_create(&handlers[i], NULL, baggageHandler, NULL);
    }

    char flightIds[FLIGHT_COUNT][10] = {"AA123", "BB456", "CC789"};
    char baggageIds[FLIGHT_COUNT][10][10] = {
        {"BG1", "BG2", "BG3"},
        {"BG4", "BG5", "BG6"},
        {"BG7", "BG8", "BG9"}
    };

    for (int i = 0; i < FLIGHT_COUNT; i++) {
        for (int j = 0; j < 3; j++) {
            addBaggage(flightIds[i], baggageIds[i][j]);
            sleep(1); // Simulate time delay between adding baggage
        }
    }

    // Allow some time for baggage handlers to process before exiting
    sleep(10);

    // Cleanup
    for (int i = 0; i < BAGGAGE_HANDLER_COUNT; i++) {
        pthread_cancel(handlers[i]);
        pthread_join(handlers[i], NULL);
    }

    pthread_mutex_destroy(&baggageQueue.mutex);
    pthread_cond_destroy(&baggageQueue.cond);

    return 0;
}