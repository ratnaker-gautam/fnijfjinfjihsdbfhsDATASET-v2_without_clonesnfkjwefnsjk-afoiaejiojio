//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <time.h>

#define NUM_ITEMS 10
#define NUM_BIDDERS 5

typedef struct {
    int item_id;
    int current_bid;
    int winning_bidder;
} item_t;

typedef struct {
    int bidder_id;
    int budget;
} bidder_t;

item_t items[NUM_ITEMS];
bidder_t bidders[NUM_BIDDERS];
pthread_mutex_t lock;

void *bidder_thread(void *arg) {
    bidder_t *bidder = (bidder_t *)arg;

    while (1) {
        pthread_mutex_lock(&lock);

        // Find an item to bid on
        int item_id = -1;
        for (int i = 0; i < NUM_ITEMS; i++) {
            if (items[i].current_bid < bidder->budget) {
                item_id = i;
                break;
            }
        }

        // If no item found, sleep for a while
        if (item_id == -1) {
            pthread_mutex_unlock(&lock);
            sleep(1);
            continue;
        }

        // Place a bid
        int new_bid = items[item_id].current_bid + 1;
        if (new_bid <= bidder->budget) {
            items[item_id].current_bid = new_bid;
            items[item_id].winning_bidder = bidder->bidder_id;
        }

        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Initialize items
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].item_id = i;
        items[i].current_bid = 0;
        items[i].winning_bidder = -1;
    }

    // Initialize bidders
    for (int i = 0; i < NUM_BIDDERS; i++) {
        bidders[i].bidder_id = i;
        bidders[i].budget = 100 + rand() % 100;
    }

    // Create bidder threads
    pthread_t bidder_threads[NUM_BIDDERS];
    for (int i = 0; i < NUM_BIDDERS; i++) {
        pthread_create(&bidder_threads[i], NULL, bidder_thread, &bidders[i]);
    }

    // Join bidder threads
    for (int i = 0; i < NUM_BIDDERS; i++) {
        pthread_join(bidder_threads[i], NULL);
    }

    // Print auction results
    printf("Auction results:\n");
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("Item %d: Winning bid: %d, Winning bidder: %d\n", items[i].item_id, items[i].current_bid, items[i].winning_bidder);
    }

    return 0;
}