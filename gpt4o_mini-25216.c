//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define ITEM_NAME_LENGTH 50
#define USERNAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float starting_price;
    float current_price;
    int highest_bidder_index;
    time_t auction_end_time;
} Item;

typedef struct {
    char username[USERNAME_LENGTH];
    float balance;
} Bidder;

Item auction_items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int item_count = 0;
int bidder_count = 0;

void add_bidder(const char *username, float balance) {
    if (bidder_count < MAX_BIDDERS) {
        strncpy(bidders[bidder_count].username, username, USERNAME_LENGTH);
        bidders[bidder_count].balance = balance;
        bidder_count++;
    } else {
        printf("Maximum number of bidders reached.\n");
    }
}

void add_item(const char *name, float starting_price, int duration) {
    if (item_count < MAX_ITEMS) {
        strncpy(auction_items[item_count].name, name, ITEM_NAME_LENGTH);
        auction_items[item_count].starting_price = starting_price;
        auction_items[item_count].current_price = starting_price;
        auction_items[item_count].highest_bidder_index = -1;
        auction_items[item_count].auction_end_time = time(NULL) + duration;
        item_count++;
    } else {
        printf("Maximum number of items reached.\n");
    }
}

void place_bid(int item_index, int bidder_index, float bid_amount) {
    if (item_index < 0 || item_index >= item_count) {
        printf("Invalid item.\n");
        return;
    }
    if (bidder_index < 0 || bidder_index >= bidder_count) {
        printf("Invalid bidder.\n");
        return;
    }
    if (bid_amount <= auction_items[item_index].current_price) {
        printf("Bid amount must be higher than the current price.\n");
        return;
    }
    if (time(NULL) > auction_items[item_index].auction_end_time) {
        printf("Auction for this item has ended.\n");
        return;
    }
    if (bid_amount > bidders[bidder_index].balance) {
        printf("Insufficient balance to place this bid.\n");
        return;
    }

    // Process the bid
    bidders[bidder_index].balance -= bid_amount;
    auction_items[item_index].current_price = bid_amount;
    auction_items[item_index].highest_bidder_index = bidder_index;
    printf("Bid placed successfully by %s for item %s: $%.2f\n", bidders[bidder_index].username, auction_items[item_index].name, bid_amount);
}

void display_auction_status() {
    printf("\nAuction Status:\n");
    for (int i = 0; i < item_count; i++) {
        printf("Item: %s\n", auction_items[i].name);
        printf("Starting Price: $%.2f\n", auction_items[i].starting_price);
        printf("Current Price: $%.2f\n", auction_items[i].current_price);
        if (auction_items[i].highest_bidder_index != -1) {
            printf("Highest Bidder: %s\n", bidders[auction_items[i].highest_bidder_index].username);
        } else {
            printf("No bids placed yet.\n");
        }
        printf("Auction Ends In: %ld seconds\n", auction_items[i].auction_end_time - time(NULL));
        printf("---------------------------\n");
    }
}

void end_auction() {
    printf("\nEnding Auctions...\n");
    for (int i = 0; i < item_count; i++) {
        if (time(NULL) >= auction_items[i].auction_end_time) {
            if (auction_items[i].highest_bidder_index != -1) {
                printf("Item '%s' sold to %s for $%.2f\n", auction_items[i].name,
                       bidders[auction_items[i].highest_bidder_index].username,
                       auction_items[i].current_price);
            } else {
                printf("Item '%s' has no bidders and remains unsold.\n", auction_items[i].name);
            }
        }
    }
}

int main() {
    // Adding Bidders
    add_bidder("Alice", 100.0);
    add_bidder("Bob", 150.0);
    add_bidder("Charlie", 200.0);

    // Adding Items to Auction
    add_item("Antique Vase", 50.0, 30); // Ends in 30 seconds
    add_item("Digital Camera", 120.0, 45); // Ends in 45 seconds

    // Placing Bids
    place_bid(0, 0, 60.0); // Alice bids on Antique Vase
    place_bid(0, 1, 80.0); // Bob outbids Alice
    place_bid(1, 2, 150.0); // Charlie bids on Digital Camera

    // Displaying Auction Status
    display_auction_status();

    // Delay for demonstration purposes
    sleep(5); // Simulating a waiting period

    // Ending Auctions
    end_auction();
    return 0;
}