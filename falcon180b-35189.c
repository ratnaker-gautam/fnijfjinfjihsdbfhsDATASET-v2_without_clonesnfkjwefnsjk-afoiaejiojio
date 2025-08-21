//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_ITEMS 10

struct item {
    char name[50];
    int bid;
    int bidder;
};

struct item items[MAX_ITEMS];
int num_items = 0;
int max_bid = 0;
int max_bidder = -1;

void add_item(char* name) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].bid = 0;
    items[num_items].bidder = -1;

    num_items++;
}

void bid_on_item(int item_id, int amount) {
    if (item_id >= num_items || item_id < 0) {
        printf("Error: Invalid item ID.\n");
        return;
    }

    if (items[item_id].bidder!= -1) {
        printf("Error: Item already has a bid.\n");
        return;
    }

    items[item_id].bid = amount;
    items[item_id].bidder = getpid();

    if (amount > max_bid) {
        max_bid = amount;
        max_bidder = getpid();
    }
}

void print_items() {
    printf("Current items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - Bid: %d - Bidder: %d\n", i+1, items[i].name, items[i].bid, items[i].bidder);
    }
}

void* auction_thread(void* arg) {
    int sleep_time = 5000; // 5 seconds

    while (num_items > 0) {
        print_items();
        printf("Auction will end in %d seconds.\n", sleep_time/1000);
        sleep(sleep_time);
        sleep_time -= 1000;
    }

    printf("Auction ended. Highest bid: %d by process %d.\n", max_bid, max_bidder);

    return NULL;
}

int main() {
    pthread_t thread_id;

    add_item("Laptop");
    add_item("Smartphone");

    bid_on_item(0, 100);
    bid_on_item(1, 200);

    pthread_create(&thread_id, NULL, auction_thread, NULL);

    while (num_items > 0) {
        sleep(1);
    }

    return 0;
}