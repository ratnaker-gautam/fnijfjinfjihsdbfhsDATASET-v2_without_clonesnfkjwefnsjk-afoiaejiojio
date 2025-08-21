//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 5
#define MAX_BID_HISTORY 100

typedef struct {
    int item_id;
    char item_name[50];
    float starting_price;
    float current_price;
    int bids_count;
} Item;

typedef struct {
    int bidder_id;
    char bidder_name[50];
    float total_spent;
    float max_bid;
    float bid_history[MAX_BID_HISTORY];
    int bid_count;
} Bidder;

Item items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int total_bidders = 0;
int total_items = 0;


void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].item_id = i + 1;
        sprintf(items[i].item_name, "Item %d", i + 1);
        items[i].starting_price = (float)(rand() % 100 + 1);
        items[i].current_price = items[i].starting_price;
        items[i].bids_count = 0;
    }
}

void register_bidder(const char *name) {
    if (total_bidders >= MAX_BIDDERS) {
        printf("Maximum number of bidders reached!\n");
        return;
    }
    bidders[total_bidders].bidder_id = total_bidders + 1;
    strcpy(bidders[total_bidders].bidder_name, name);
    bidders[total_bidders].total_spent = 0.0f;
    bidders[total_bidders].max_bid = 0.0f;
    bidders[total_bidders].bid_count = 0;
    total_bidders++;
    printf("Registered bidder: %s (ID: %d)\n", name, total_bidders);
}

void display_items() {
    printf("\nAvailable Items for Bid:\n");
    for (int i = 0; i < total_items; i++) {
        printf("ID: %d | Name: %s | Current Price: $%.2f\n", 
               items[i].item_id, items[i].item_name, items[i].current_price);
    }
}

void place_bid(int bidder_id, int item_id, float bid_amount) {
    if (bidder_id > total_bidders || bidder_id < 1) {
        printf("Invalid bidder ID!\n");
        return;
    }
    if (item_id > total_items || item_id < 1) {
        printf("Invalid item ID!\n");
        return;
    }

    if (bid_amount <= items[item_id - 1].current_price) {
        printf("Bid must be higher than current price!\n");
        return;
    }

    bidders[bidder_id - 1].total_spent += bid_amount;
    bidders[bidder_id - 1].bid_history[bidders[bidder_id - 1].bid_count++] = bid_amount;
    bidders[bidder_id - 1].max_bid = bid_amount;
    items[item_id - 1].current_price = bid_amount;
    items[item_id - 1].bids_count++;

    printf("Bid placed successfully! Bidder ID: %d, Item: %s, Amount: $%.2f\n",
            bidder_id, items[item_id - 1].item_name, bid_amount);
}

void display_bidder_info(int bidder_id) {
    if (bidder_id < 1 || bidder_id > total_bidders) {
        printf("Invalid bidder ID!\n");
        return;
    }

    Bidder b = bidders[bidder_id - 1];
    printf("\nBidder Info:\n");
    printf("ID: %d | Name: %s | Total Spent: $%.2f | Max Bid: $%.2f | Bids Count: %d\n",
           b.bidder_id, b.bidder_name, b.total_spent, b.max_bid, b.bid_count);
    printf("Bid History: ");
    for (int i = 0; i < b.bid_count; i++) {
        printf("$%.2f ", b.bid_history[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Initialize items
    initialize_items();
    total_items = MAX_ITEMS;

    // Simulate registrations and bidding
    register_bidder("Alice");
    register_bidder("Bob");
    register_bidder("Carol");

    // Display items
    display_items();

    // Simulate bidding
    place_bid(1, 1, 50.0); // Alice bids for Item 1
    place_bid(2, 1, 60.0); // Bob bids for Item 1
    place_bid(3, 1, 55.0); // Carol tries to bid lower

    // Display bidder information
    display_bidder_info(1);
    display_bidder_info(2);
    display_bidder_info(3);

    return 0;
}