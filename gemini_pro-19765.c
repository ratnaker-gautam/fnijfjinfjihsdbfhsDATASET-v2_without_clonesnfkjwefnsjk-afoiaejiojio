//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Structure to store a bid
typedef struct bid {
    int bidder_id;
    int item_id;
    int price;
} bid_t;

// Structure to store an item
typedef struct item {
    int id;
    char *name;
    int starting_price;
    int current_price;
    int highest_bidder;
    int num_bids;
    bid_t *bids;
} item_t;

// Structure to store the auction
typedef struct auction {
    int num_items;
    item_t *items;
} auction_t;

// Function to create a new bid
bid_t *create_bid(int bidder_id, int item_id, int price) {
    bid_t *bid = (bid_t *) malloc(sizeof(bid_t));
    bid->bidder_id = bidder_id;
    bid->item_id = item_id;
    bid->price = price;
    return bid;
}

// Function to create a new item
item_t *create_item(int id, char *name, int starting_price) {
    item_t *item = (item_t *) malloc(sizeof(item_t));
    item->id = id;
    item->name = name;
    item->starting_price = starting_price;
    item->current_price = starting_price;
    item->highest_bidder = -1;
    item->num_bids = 0;
    item->bids = NULL;
    return item;
}

// Function to create a new auction
auction_t *create_auction(int num_items) {
    auction_t *auction = (auction_t *) malloc(sizeof(auction_t));
    auction->num_items = num_items;
    auction->items = (item_t *) malloc(sizeof(item_t) * num_items);
    return auction;
}

// Function to add a bid to an item
void add_bid(item_t *item, bid_t *bid) {
    item->bids = (bid_t *) realloc(item->bids, sizeof(bid_t) * (item->num_bids + 1));
    item->bids[item->num_bids] = *bid;
    item->num_bids++;

    if (bid->price > item->current_price) {
        item->current_price = bid->price;
        item->highest_bidder = bid->bidder_id;
    }
}

// Function to print the details of an item
void print_item(item_t *item) {
    printf("Item ID: %d\n", item->id);
    printf("Item Name: %s\n", item->name);
    printf("Starting Price: %d\n", item->starting_price);
    printf("Current Price: %d\n", item->current_price);
    printf("Highest Bidder: %d\n", item->highest_bidder);
    printf("Number of Bids: %d\n", item->num_bids);
    for (int i = 0; i < item->num_bids; i++) {
        printf("Bid %d: Bidder ID: %d, Price: %d\n", i + 1, item->bids[i].bidder_id, item->bids[i].price);
    }
    printf("\n");
}

// Function to print the details of an auction
void print_auction(auction_t *auction) {
    for (int i = 0; i < auction->num_items; i++) {
        print_item(&auction->items[i]);
    }
}

// Function to run the auction
void run_auction(auction_t *auction) {
    while (1) {
        int item_id;
        int bid_price;
        int bidder_id;

        printf("Enter the item ID: ");
        scanf("%d", &item_id);

        printf("Enter the bid price: ");
        scanf("%d", &bid_price);

        printf("Enter the bidder ID: ");
        scanf("%d", &bidder_id);

        bid_t *bid = create_bid(bidder_id, item_id, bid_price);
        add_bid(&auction->items[item_id - 1], bid);

        printf("Item %d is currently at £%d\n", item_id, auction->items[item_id - 1].current_price);

        int choice;
        printf("Do you want to continue bidding? (1 for yes, 0 for no): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }
    }

    print_auction(auction);
}

int main() {
    // Create an auction with 3 items
    auction_t *auction = create_auction(3);

    // Add items to the auction
    auction->items[0] = *create_item(1, "iPhone 13 Pro", 999);
    auction->items[1] = *create_item(2, "MacBook Pro", 1499);
    auction->items[2] = *create_item(3, "Apple Watch", 399);

    // Run the auction
    run_auction(auction);

    return 0;
}