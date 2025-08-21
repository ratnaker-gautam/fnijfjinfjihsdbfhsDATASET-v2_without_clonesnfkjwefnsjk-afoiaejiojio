//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_BIDders 20

struct Item {
    char name[20];
    int starting_price;
    int current_price;
    int num_bids;
    struct Bidder * bidders;
};

struct Bidder {
    char name[20];
    int bid_amount;
    struct Item *item_won;
};

void initialize_items(struct Item *items) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].starting_price = 0;
        items[i].current_price = 0;
        items[i].num_bids = 0;
        items[i].bidders = NULL;
    }
}

void initialize_bidders(struct Bidder *bidders) {
    for (int i = 0; i < MAX_BIDders; i++) {
        bidders[i].name[0] = '\0';
        bidders[i].bid_amount = 0;
        bidders[i].item_won = NULL;
    }
}

void add_item(struct Item *items, char *name, int starting_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].starting_price = starting_price;
            items[i].current_price = starting_price;
            items[i].num_bids = 0;
            items[i].bidders = NULL;
            return;
        }
    }

    printf("Error: No more items can be added.\n");
}

void add_bidder(struct Bidder *bidders, char *name, int bid_amount) {
    for (int i = 0; i < MAX_BIDders; i++) {
        if (bidders[i].name[0] == '\0') {
            strcpy(bidders[i].name, name);
            bidders[i].bid_amount = bid_amount;
            bidders[i].item_won = NULL;
            return;
        }
    }

    printf("Error: No more bidders can be added.\n");
}

void place_bid(struct Item *items, struct Bidder *bidders, int item_index, int bid_amount) {
    struct Item *item = &items[item_index];
    struct Bidder *bidder = NULL;

    for (int i = 0; i < item->num_bids; i++) {
        if (bidders[i].name == bidder->name) {
            bidder = &bidders[i];
            break;
        }
    }

    if (bidder) {
        if (bid_amount > bidder->bid_amount) {
            bidder->bid_amount = bid_amount;
            item->current_price = bid_amount;
            item->num_bids++;
        }
    } else {
        add_bidder(bidders, bidder->name, bid_amount);
        item->current_price = bid_amount;
        item->num_bids++;
    }
}

void conduct_auction(struct Item *items) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item: %s\n", items[i].name);
        printf("Starting Price: %d\n", items[i].starting_price);
        printf("Current Price: %d\n", items[i].current_price);
        printf("Number of Bids: %d\n", items[i].num_bids);
        printf("Bidders:\n");
        for (int j = 0; j < items[i].num_bids; j++) {
            printf("  %s: %d\n", items[i].bidders[j].name, items[i].bidders[j].bid_amount);
        }
        printf("\n");
    }
}

int main() {
    struct Item items[MAX_ITEMS];
    struct Bidder bidders[MAX_BIDders];

    initialize_items(items);
    initialize_bidders(bidders);

    add_item(items, "Laptop", 500);
    add_item(items, "Phone", 300);
    add_item(items, "Watch", 200);

    add_bidder(bidders, "John Doe", 250);
    add_bidder(bidders, "Jane Doe", 320);
    add_bidder(bidders, "Bill Smith", 400);

    place_bid(items, bidders, 0, 420);
    place_bid(items, bidders, 2, 220);

    conduct_auction(items);

    return 0;
}