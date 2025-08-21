//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_BAGS 100
#define MAX_TERMINALS 10
#define MAX_CONVEYORS 10
#define MAX_BAGGAGE_HANDLERS 10

typedef struct {
    int id;
    int terminal;
    int conveyor;
    int baggage_handler;
    int status; // 0 = waiting, 1 = moving, 2 = arrived
} bag;

typedef struct {
    int id;
    int terminal;
    int conveyor;
    int baggage_handler;
    int status; // 0 = idle, 1 = moving
} conveyor;

typedef struct {
    int id;
    int terminal;
    int status; // 0 = idle, 1 = working
} baggage_handler;

bag bags[MAX_BAGS];
conveyor conveyors[MAX_CONVEYORS];
baggage_handler baggage_handlers[MAX_BAGGAGE_HANDLERS];

pthread_mutex_t mutex_bags;
pthread_mutex_t mutex_conveyors;
pthread_mutex_t mutex_baggage_handlers;

void *run_baggage_handler(void *arg) {
    int baggage_handler_id = *(int *)arg;

    while (1) {
        pthread_mutex_lock(&mutex_bags);
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].status == 0 && bags[i].terminal == baggage_handlers[baggage_handler_id].terminal && bags[i].baggage_handler == -1) {
                bags[i].status = 1;
                bags[i].baggage_handler = baggage_handler_id;
                break;
            }
        }
        pthread_mutex_unlock(&mutex_bags);

        pthread_mutex_lock(&mutex_conveyors);
        for (int i = 0; i < MAX_CONVEYORS; i++) {
            if (conveyors[i].status == 0 && conveyors[i].terminal == baggage_handlers[baggage_handler_id].terminal && conveyors[i].baggage_handler == -1) {
                conveyors[i].status = 1;
                conveyors[i].baggage_handler = baggage_handler_id;
                break;
            }
        }
        pthread_mutex_unlock(&mutex_conveyors);

        pthread_mutex_lock(&mutex_bags);
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].status == 1 && bags[i].baggage_handler == baggage_handler_id) {
                bags[i].status = 2;
                break;
            }
        }
        pthread_mutex_unlock(&mutex_bags);

        pthread_mutex_lock(&mutex_conveyors);
        for (int i = 0; i < MAX_CONVEYORS; i++) {
            if (conveyors[i].status == 1 && conveyors[i].baggage_handler == baggage_handler_id) {
                conveyors[i].status = 0;
                break;
            }
        }
        pthread_mutex_unlock(&mutex_conveyors);

        sleep(1);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_mutex_init(&mutex_bags, NULL);
    pthread_mutex_init(&mutex_conveyors, NULL);
    pthread_mutex_init(&mutex_baggage_handlers, NULL);

    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].terminal = rand() % MAX_TERMINALS;
        bags[i].conveyor = rand() % MAX_CONVEYORS;
        bags[i].baggage_handler = -1;
        bags[i].status = 0;
    }

    for (int i = 0; i < MAX_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].terminal = rand() % MAX_TERMINALS;
        conveyors[i].baggage_handler = -1;
        conveyors[i].status = 0;
    }

    for (int i = 0; i < MAX_BAGGAGE_HANDLERS; i++) {
        baggage_handlers[i].id = i;
        baggage_handlers[i].terminal = rand() % MAX_TERMINALS;
        baggage_handlers[i].status = 0;

        pthread_t thread;
        pthread_create(&thread, NULL, run_baggage_handler, &baggage_handlers[i].id);
    }

    while (1) {
        sleep(1);

        pthread_mutex_lock(&mutex_bags);
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].status == 2) {
                printf("Bag %d arrived at terminal %d\n", bags[i].id, bags[i].terminal);
            }
        }
        pthread_mutex_unlock(&mutex_bags);
    }

    return 0;
}