//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int id;
    int item_id;
    int bid;
} Bidder;

typedef struct {
    int id;
    int highest_bid;
    int winner_id;
} Item;

void *bid(void *arg) {
    Bidder *bidder = (Bidder *) arg;
    Item *item = (Item *) malloc(sizeof(Item));
    item->id = bidder->item_id;
    item->highest_bid = bidder->bid;
    item->winner_id = bidder->id;

    printf("Bidder %d placed a bid of $%d on item %d\n", bidder->id, bidder->bid, bidder->item_id);
    sleep(1);

    free(item);
    return NULL;
}

void *auction(void *arg) {
    Item *item = (Item *) arg;

    printf("Auction for item %d started\n", item->id);
    sleep(2);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, bid, (void *) &((Bidder *) malloc(sizeof(Bidder)))->id);
    }

    printf("Auction for item %d ended\n", item->id);
    sleep(2);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Item items[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        items[i].id = i + 1;
        pthread_create(&threads[i], NULL, auction, (void *) &items[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}