//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100

typedef struct {
    char name[50];
    int id;
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int id;
    int price;
    int bid_count;
} Item;

void init_item(Item* item) {
    item->id = rand() % MAX_ITEMS;
    item->price = rand() % 100;
    item->bid_count = 0;
    sprintf(item->name, "Item %d", item->id);
}

void init_bidder(Bidder* bidder) {
    bidder->id = rand() % MAX_BIDDERS;
    bidder->bid = 0;
    sprintf(bidder->name, "Bidder %d", bidder->id);
}

void start_auction(Item* item, Bidder* bidders, int num_bidders) {
    printf("Starting auction for %s\n", item->name);
    int i;
    for (i = 0; i < num_bidders; i++) {
        bidders[i].bid = 0;
    }
    time_t start_time = time(NULL);
    time_t end_time = start_time + 60; // auction lasts for 60 seconds
    while (difftime(time(NULL), end_time) > 0) {
        printf("Current highest bid: $%d by %s\n", item->bid_count, item->name);
        int j;
        for (j = 0; j < num_bidders; j++) {
            if (bidders[j].bid == item->bid_count) {
                printf("Tie between %s and %s\n", bidders[j].name, item->name);
            }
        }
        sleep(1);
    }
    printf("Auction ended. %s won with a bid of $%d!\n", item->name, item->bid_count);
}

int main() {
    srand(time(NULL));
    Item item;
    init_item(&item);
    Bidder bidders[MAX_BIDDERS];
    int num_bidders = 0;
    while (num_bidders < MAX_BIDDERS) {
        Bidder bidder;
        init_bidder(&bidder);
        if (strcmp(bidder.name, item.name)!= 0) {
            bidders[num_bidders] = bidder;
            num_bidders++;
        }
    }
    start_auction(&item, bidders, num_bidders);
    return 0;
}