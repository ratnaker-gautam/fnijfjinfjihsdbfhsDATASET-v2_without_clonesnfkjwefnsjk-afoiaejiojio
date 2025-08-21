//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct item {
    char name[50];
    float reserve_price;
    float current_bid;
    int num_bids;
    int winning_bidder;
} item;

typedef struct bidder {
    char name[50];
    float balance;
} bidder;

item items[MAX_ITEMS];
bidder bidders[MAX_BIDS];
int num_items = 0;
int num_bidders = 0;

void add_item(char *name, float reserve_price) {
    strcpy(items[num_items].name, name);
    items[num_items].reserve_price = reserve_price;
    items[num_items].current_bid = 0.0;
    items[num_items].num_bids = 0;
    items[num_items].winning_bidder = -1;
    num_items++;
}

void add_bidder(char *name, float balance) {
    strcpy(bidders[num_bidders].name, name);
    bidders[num_bidders].balance = balance;
    num_bidders++;
}

void place_bid(int item_id, int bidder_id, float amount) {
    if (amount <= items[item_id].current_bid) {
        printf("Error: Bid must be greater than the current bid.\n");
        return;
    }
    if (amount > bidders[bidder_id].balance) {
        printf("Error: Bidder does not have enough balance.\n");
        return;
    }
    items[item_id].current_bid = amount;
    items[item_id].num_bids++;
    items[item_id].winning_bidder = bidder_id;
}

void end_auction() {
    for (int i = 0; i < num_items; i++) {
        if (items[i].current_bid >= items[i].reserve_price) {
            printf("Item %s sold to %s for %f.\n", items[i].name, bidders[items[i].winning_bidder].name, items[i].current_bid);
        } else {
            printf("Item %s did not meet its reserve price.\n", items[i].name);
        }
    }
}

int main() {
    add_item("Mona Lisa", 1000000.0);
    add_item("Starry Night", 800000.0);
    add_item("Guernica", 600000.0);

    add_bidder("Alice", 1000000.0);
    add_bidder("Bob", 800000.0);
    add_bidder("Carol", 600000.0);

    place_bid(0, 0, 900000.0);
    place_bid(1, 1, 700000.0);
    place_bid(2, 2, 500000.0);

    end_auction();

    return 0;
}