//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_AIRPORTS 2
#define NUM_THREADS 4

typedef struct {
    int id;
    char destination;
    int status;
    pthread_mutex_t lock;
} Bag;

Bag bags[NUM_BAGS];
char airports[NUM_AIRPORTS] = {'A', 'B'};
int num_bags_at_airport[NUM_AIRPORTS] = {0};

void *bag_handler(void *arg) {
    int i;
    char from_airport;
    int num_bags;

    pthread_t thread_id = pthread_self();
    printf("Thread %d started\n", thread_id);

    for (i = 0; i < NUM_BAGS; i++) {
        pthread_mutex_lock(&bags[i].lock);
        from_airport = bags[i].destination;
        num_bags = num_bags_at_airport[from_airport];
        num_bags_at_airport[from_airport]--;
        pthread_mutex_unlock(&bags[i].lock);

        printf("Bag %d picked up from airport %c\n", i+1, from_airport);
        sleep(1);

        pthread_mutex_lock(&bags[i].lock);
        bags[i].destination = airports[rand() % NUM_AIRPORTS];
        num_bags_at_airport[bags[i].destination]++;
        pthread_mutex_unlock(&bags[i].lock);

        printf("Bag %d dropped off at airport %c\n", i+1, bags[i].destination);
        sleep(1);
    }

    printf("Thread %d ended\n", thread_id);
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    srand(time(0));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i+1;
        bags[i].destination = airports[rand() % NUM_AIRPORTS];
        bags[i].status = 0;
        pthread_mutex_init(&bags[i].lock, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, bag_handler, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}