//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_AUCTION_ITEMS 10
#define NUM_BIDDERS 5

typedef struct {
    int item_id;
    int current_bid;
    int winning_bidder_id;
} auction_item_t;

typedef struct {
    int bidder_id;
    int max_bid;
    pthread_t thread_id;
} bidder_t;

auction_item_t auction_items[NUM_AUCTION_ITEMS];
bidder_t bidders[NUM_BIDDERS];

pthread_mutex_t auction_items_lock;
pthread_cond_t auction_items_cv;

void *bidder_thread(void *arg) {
    bidder_t *bidder = (bidder_t *)arg;

    while (1) {
        pthread_mutex_lock(&auction_items_lock);

        for (int i = 0; i < NUM_AUCTION_ITEMS; i++) {
            auction_item_t *item = &auction_items[i];

            if (item->current_bid < bidder->max_bid) {
                item->current_bid = bidder->max_bid;
                item->winning_bidder_id = bidder->bidder_id;

                printf("Bidder %d placed a bid of %d on item %d\n", bidder->bidder_id, item->current_bid, item->item_id);
            }
        }

        pthread_cond_wait(&auction_items_cv, &auction_items_lock);

        pthread_mutex_unlock(&auction_items_lock);
    }

    return NULL;
}

int main() {
    pthread_mutex_init(&auction_items_lock, NULL);
    pthread_cond_init(&auction_items_cv, NULL);

    for (int i = 0; i < NUM_AUCTION_ITEMS; i++) {
        auction_items[i].item_id = i;
        auction_items[i].current_bid = 0;
        auction_items[i].winning_bidder_id = -1;
    }

    for (int i = 0; i < NUM_BIDDERS; i++) {
        bidders[i].bidder_id = i;
        bidders[i].max_bid = rand() % 100;
        pthread_create(&bidders[i].thread_id, NULL, bidder_thread, &bidders[i]);
    }

    while (1) {
        pthread_cond_broadcast(&auction_items_cv);

        sleep(1);
    }

    pthread_mutex_destroy(&auction_items_lock);
    pthread_cond_destroy(&auction_items_cv);

    return 0;
}