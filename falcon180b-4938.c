//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3
#define NUM_ITEMS 5

typedef struct {
    int item_id;
    int bid;
    int bidder_id;
} Bid;

Bid bids[NUM_ITEMS];
int highest_bid[NUM_ITEMS];
int highest_bidder[NUM_ITEMS];
int current_price[NUM_ITEMS];
int item_id_counter = 1;

void *bid_thread(void *arg) {
    int thread_id = *(int *) arg;
    int i;

    for (i = 0; i < NUM_ITEMS; i++) {
        if (bids[i].bidder_id!= thread_id) {
            if (bids[i].bid > current_price[i]) {
                current_price[i] = bids[i].bid;
                highest_bid[i] = bids[i].bid;
                highest_bidder[i] = bids[i].bidder_id;
            }
        }
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, bid_thread, (void *) &i);
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        bids[i].item_id = item_id_counter++;
        bids[i].bid = 0;
        bids[i].bidder_id = 0;
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        printf("Item %d starting price: $0\n", bids[i].item_id);
    }

    sleep(1);

    for (i = 0; i < NUM_ITEMS; i++) {
        bids[i].bid = rand() % 100;
        bids[i].bidder_id = rand() % NUM_THREADS + 1;
        printf("Bid placed for item %d by bidder %d: $%d\n", bids[i].item_id, bids[i].bidder_id, bids[i].bid);
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        printf("Highest bid for item %d: $%d by bidder %d\n", bids[i].item_id, highest_bid[i], highest_bidder[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}