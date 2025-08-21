//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_BIDS 1000

typedef struct {
    char name[50];
    int id;
} Bidder;

typedef struct {
    char name[100];
    int id;
    int highest_bid;
} Item;

typedef struct {
    int bidder_id;
    int item_id;
    int amount;
    time_t timestamp;
} Bid;

Bidder bidders[MAX_BIDDERS];
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int num_bidders = 0;
int num_items = 0;
int num_bids = 0;

void register_bidder(char* name) {
    strcpy(bidders[num_bidders].name, name);
    bidders[num_bidders].id = num_bidders + 1;
    num_bidders++;
}

void add_item(char* name, int id) {
    strcpy(items[num_items].name, name);
    items[num_items].id = id;
    num_items++;
}

void place_bid(int bidder_id, int item_id, int amount) {
    bids[num_bids].bidder_id = bidder_id;
    bids[num_bids].item_id = item_id;
    bids[num_bids].amount = amount;
    bids[num_bids].timestamp = time(NULL);
    num_bids++;
}

int main() {
    register_bidder("Alice");
    register_bidder("Bob");
    register_bidder("Charlie");
    add_item("Laptop", 1);
    add_item("Phone", 2);
    place_bid(1, 1, 100);
    place_bid(2, 1, 200);
    place_bid(3, 2, 300);
    return 0;
}