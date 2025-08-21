//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_ITEMS 100
#define CAPACITY 50

typedef struct {
    int weight;
    int value;
} Item;

// A global array of items
Item items[MAX_ITEMS];
int num_items = 0;

typedef struct {
    int thread_id;
    int* total_value;
} ThreadData;

// Function to compare items based on value-to-weight ratio
int compare(const void* a, const void* b) {
    Item* item1 = (Item*)a;
    Item* item2 = (Item*)b;
    double ratio1 = (double)item1->value / item1->weight;
    double ratio2 = (double)item2->value / item2->weight;
    
    return (ratio1 < ratio2) ? -1 : 1;
}

// Greedy Knapsack algorithm worker function
void* knapsack(void* thread_data) {
    ThreadData* data = (ThreadData*)thread_data;
    int thread_id = data->thread_id;
    int* total_value = data->total_value;

    int local_value = 0;
    int current_weight = 0;

    for (int i = thread_id; i < num_items; i += NUM_THREADS) {
        if (current_weight + items[i].weight <= CAPACITY) {
            current_weight += items[i].weight;
            local_value += items[i].value;
        }
    }

    *total_value += local_value;
    pthread_exit(NULL);
}

int main() {
    // Initialize items
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].weight = rand() % 20 + 1;  // weight between 1 and 20
        items[i].value = rand() % 100 + 1;  // value between 1 and 100
        num_items++;
    }

    // Sort items based on value to weight ratio
    qsort(items, num_items, sizeof(Item), compare);

    // Create threads
    pthread_t threads[NUM_THREADS];
    int total_value = 0;
    ThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].total_value = &total_value;
        pthread_create(&threads[i], NULL, knapsack, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total value in knapsack: %d\n", total_value);
    return 0;
}