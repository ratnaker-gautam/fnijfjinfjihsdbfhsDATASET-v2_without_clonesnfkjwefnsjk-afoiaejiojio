//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAG_SIZE 50
#define MAX_BAGS 10

typedef struct {
    char bag_id[MAX_BAG_SIZE];
    int weight;
} Bag;

Bag baggage[MAX_BAGS];
int bag_count = 0;
sem_t bag_sem;

void* check_in_bags(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        sleep(rand() % 3); // Simulate time taken to check-in each bag
        Bag new_bag;
        sprintf(new_bag.bag_id, "Bag_%d", i + 1);
        new_bag.weight = (rand() % 21) + 1; // Bag weight between 1 and 20
        sem_wait(&bag_sem);
        
        baggage[bag_count] = new_bag;
        bag_count++;
        
        printf("Checked in: %s - %d kg\n", new_bag.bag_id, new_bag.weight);
        sem_post(&bag_sem);
    }
    return NULL;
}

void* sort_bags(void* arg) {
    while (1) {
        sleep(rand() % 3); // Simulate sorting time
        sem_wait(&bag_sem);
        
        if (bag_count == 0) {
            sem_post(&bag_sem);
            break;
        }

        Bag sorted_bag = baggage[--bag_count];
        printf("Sorted: %s - %d kg\n", sorted_bag.bag_id, sorted_bag.weight);
        sem_post(&bag_sem);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t check_in_thread, sort_thread;
    
    sem_init(&bag_sem, 0, 1);
    
    pthread_create(&check_in_thread, NULL, check_in_bags, NULL);
    pthread_create(&sort_thread, NULL, sort_bags, NULL);
    
    pthread_join(check_in_thread, NULL);
    
    // End sorting after check-in is complete
    sem_wait(&bag_sem);
    bag_count = 0; // Signal sorting to end
    sem_post(&bag_sem);
    
    pthread_join(sort_thread, NULL);
    
    sem_destroy(&bag_sem);
    
    printf("Baggage handling simulation complete.\n");
    return 0;
}