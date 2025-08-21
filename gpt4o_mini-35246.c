//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_CONVEYORS 3
#define MAX_WAIT_TIME 5
#define MAX_BAG_WEIGHT 50

typedef struct {
    int id;
    int weight;
} Bag;

typedef struct {
    Bag* bags[NUM_BAGS];
    int front, rear;
} Conveyor;

Conveyor conveyors[NUM_CONVEYORS];
sem_t conveyor_sem[NUM_CONVEYORS];

void* baggage_handler(void* arg) {
    int id = *(int*)arg;
    free(arg);
    
    while (1) {
        Bag* new_bag = (Bag*)malloc(sizeof(Bag));
        new_bag->id = rand() % 1000; // Random ID
        new_bag->weight = rand() % MAX_BAG_WEIGHT + 1; // Random weight between 1 and 50

        printf("\033[0;33mBaggage Handler %d: Bag %d (Weight: %d) created.\033[0m\n", id, new_bag->id, new_bag->weight);
        
        int assigned_conveyor = rand() % NUM_CONVEYORS;

        sem_wait(&conveyor_sem[assigned_conveyor]);
        
        Conveyor* conveyor = &conveyors[assigned_conveyor];
        
        if ((conveyor->rear + 1) % NUM_BAGS != conveyor->front) { // Check if there is space
            conveyor->bags[conveyor->rear] = new_bag;
            conveyor->rear = (conveyor->rear + 1) % NUM_BAGS;
            printf("\033[0;34mBag %d loaded onto Conveyor %d.\033[0m\n", new_bag->id, assigned_conveyor);
        } else {
            printf("\033[0;31mConveyor %d is full! Bag %d is left behind.\033[0m\n", assigned_conveyor, new_bag->id);
            free(new_bag);
        }
        sleep(rand() % MAX_WAIT_TIME); // Simulate time between bag creations
        sem_post(&conveyor_sem[assigned_conveyor]);
    }
    return NULL;
}

void* conveyor_belt(void* arg) {
    int id = *(int*)arg;
    free(arg);
    
    while (1) {
        sleep(rand() % MAX_WAIT_TIME);
        
        Conveyor* conveyor = &conveyors[id];
        if (conveyor->front != conveyor->rear) { // Check if not empty
            Bag* bag = conveyor->bags[conveyor->front];
            printf("\033[0;32mConveyor %d: Bag %d (Weight: %d) is moving down the line.\033[0m\n",
                   id, bag->id, bag->weight);
            conveyor->front = (conveyor->front + 1) % NUM_BAGS;
            free(bag);
        } else {
            printf("\033[0;35mConveyor %d is empty. Nothing to process.\033[0m\n", id);
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].front = 0;
        conveyors[i].rear = 0;
        sem_init(&conveyor_sem[i], 0, 1);
    }
    
    pthread_t handlers[NUM_CONVEYORS];
    pthread_t conveyor_threads[NUM_CONVEYORS];

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_create(&conveyor_threads[i], NULL, conveyor_belt, id);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_create(&handlers[i], NULL, baggage_handler, id);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(handlers[i], NULL);
        pthread_join(conveyor_threads[i], NULL);
    }
    
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_sem[i]);
    }

    return 0;
}