//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CHECKERS 4
#define NUM_CONVEYORS 4
#define NUM_LOADERS 2

pthread_mutex_t conveyor_locks[NUM_CONVEYORS];
sem_t empty_conveyors;
sem_t full_conveyors;
sem_t bags_checked;
sem_t bags_loaded;

struct Bag {
    int id;
    int size;
    int conveyor;
};

struct BagQueue {
    struct Bag bags[NUM_BAGS];
    int head;
    int tail;
};

struct BagQueue conveyor_queues[NUM_CONVEYORS];

void init_bag_queues() {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_queues[i].head = 0;
        conveyor_queues[i].tail = 0;
    }
}

void enqueue_bag(struct BagQueue *queue, struct Bag bag) {
    queue->bags[queue->tail] = bag;
    queue->tail = (queue->tail + 1) % NUM_BAGS;
}

struct Bag dequeue_bag(struct BagQueue *queue) {
    struct Bag bag = queue->bags[queue->head];
    queue->head = (queue->head + 1) % NUM_BAGS;
    return bag;
}

void *checker_thread(void *arg) {
    while (1) {
        sem_wait(&bags_checked);
        sem_wait(&empty_conveyors);
        pthread_mutex_lock(&conveyor_locks[rand() % NUM_CONVEYORS]);
        struct Bag bag = dequeue_bag(&conveyor_queues[rand() % NUM_CONVEYORS]);
        printf("Checker %d checked bag %d.\n", (int)arg, bag.id);
        pthread_mutex_unlock(&conveyor_locks[bag.conveyor]);
        sem_post(&full_conveyors);
    }
}

void *loader_thread(void *arg) {
    while (1) {
        sem_wait(&bags_loaded);
        sem_wait(&full_conveyors);
        pthread_mutex_lock(&conveyor_locks[rand() % NUM_CONVEYORS]);
        struct Bag bag = dequeue_bag(&conveyor_queues[rand() % NUM_CONVEYORS]);
        printf("Loader %d loaded bag %d.\n", (int)arg, bag.id);
        pthread_mutex_unlock(&conveyor_locks[bag.conveyor]);
        sem_post(&empty_conveyors);
    }
}

int main() {
    srand(time(NULL));
    init_bag_queues();
    sem_init(&empty_conveyors, 0, NUM_CONVEYORS);
    sem_init(&full_conveyors, 0, 0);
    sem_init(&bags_checked, 0, 0);
    sem_init(&bags_loaded, 0, 0);
    pthread_t checker_threads[NUM_CHECKERS];
    pthread_t loader_threads[NUM_LOADERS];
    for (int i = 0; i < NUM_CHECKERS; i++) {
        pthread_create(&checker_threads[i], NULL, checker_thread, (void *)i);
    }
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_create(&loader_threads[i], NULL, loader_thread, (void *)i);
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        struct Bag bag;
        bag.id = i;
        bag.size = rand() % 10 + 1;
        bag.conveyor = rand() % NUM_CONVEYORS;
        sem_wait(&empty_conveyors);
        pthread_mutex_lock(&conveyor_locks[bag.conveyor]);
        enqueue_bag(&conveyor_queues[bag.conveyor], bag);
        pthread_mutex_unlock(&conveyor_locks[bag.conveyor]);
        sem_post(&bags_checked);
    }
    for (int i = 0; i < NUM_CHECKERS; i++) {
        pthread_join(checker_threads[i], NULL);
    }
    for (int i = 0; i < NUM_LOADERS; i++) {
        pthread_join(loader_threads[i], NULL);
    }
    return 0;
}