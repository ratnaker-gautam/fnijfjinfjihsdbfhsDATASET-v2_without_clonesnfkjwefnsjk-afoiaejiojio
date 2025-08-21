//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Item to be auctioned
struct item {
    int id;
    char *name;
    double price;
};

// Bidder thread
void *bidder(void *arg) {
    struct item *item = (struct item *)arg;

    while (1) {
        // Generate a random bid
        double bid = item->price + (rand() % 100) / 100.0;

        // Update the item's price if the bid is higher
        if (bid > item->price) {
            item->price = bid;
            printf("Bidder %d bid $%.2f for item %d\n", pthread_self(), bid, item->id);
        }

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return NULL;
}

int main() {
    // Create an item to be auctioned
    struct item item = {
        .id = 1,
        .name = "Item 1",
        .price = 100.0
    };

    // Create a thread pool of bidders
    pthread_t bidders[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&bidders[i], NULL, bidder, &item);
    }

    // Join the thread pool
    for (int i = 0; i < 10; i++) {
        pthread_join(bidders[i], NULL);
    }

    // Print the final price of the item
    printf("Final price: $%.2f\n", item.price);

    return 0;
}