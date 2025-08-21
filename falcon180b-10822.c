//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3
#define MAX_ITEMS 10

// Struct to hold item information
typedef struct {
    int id;
    char name[50];
    int price;
} Item;

// Struct to hold thread data
typedef struct {
    int thread_id;
    Item items[MAX_ITEMS];
} ThreadData;

// Function prototypes
void *auctionThread(void *arg);
void displayItems(Item items[], int num_items);

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Populate item arrays for each thread
    for (int i = 0; i < NUM_THREADS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            thread_data[i].items[j].id = i * MAX_ITEMS + j + 1;
            sprintf(thread_data[i].items[j].name, "Item %d", thread_data[i].items[j].id);
            thread_data[i].items[j].price = rand() % 100;
        }
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        pthread_create(&threads[i], NULL, auctionThread, (void *)&thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *auctionThread(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    int thread_id = thread_data->thread_id;

    printf("Thread %d starting auction...\n", thread_id);
    sleep(1);

    displayItems(thread_data->items, MAX_ITEMS);

    printf("Thread %d auction ended.\n", thread_id);

    return NULL;
}

void displayItems(Item items[], int num_items) {
    printf("Items for sale in Thread %d:\n", num_items);
    for (int i = 0; i < num_items; i++) {
        printf("ID: %d, Name: %s, Price: $%d\n", items[i].id, items[i].name, items[i].price);
    }
}