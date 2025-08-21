//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Item structure
typedef struct Item {
    int id;
    char name[50];
    float reserve_price;
    float current_bid;
    int highest_bidder;
} Item;

// Bidder structure
typedef struct Bidder {
    int id;
    char name[50];
    float balance;
} Bidder;

// Auction structure
typedef struct Auction {
    Item item;
    Bidder bidders[10];
    int num_bidders;
    int current_bidder;
    float current_bid;
} Auction;

// Function to create a new item
Item create_item(int id, char *name, float reserve_price) {
    Item item;
    item.id = id;
    strcpy(item.name, name);
    item.reserve_price = reserve_price;
    item.current_bid = 0;
    item.highest_bidder = -1;
    return item;
}

// Function to create a new bidder
Bidder create_bidder(int id, char *name, float balance) {
    Bidder bidder;
    bidder.id = id;
    strcpy(bidder.name, name);
    bidder.balance = balance;
    return bidder;
}

// Function to start a new auction
Auction start_auction(Item item, Bidder bidders[], int num_bidders) {
    Auction auction;
    auction.item = item;
    for (int i = 0; i < num_bidders; i++) {
        auction.bidders[i] = bidders[i];
    }
    auction.num_bidders = num_bidders;
    auction.current_bidder = -1;
    auction.current_bid = 0;
    return auction;
}

// Function to place a bid
int place_bid(Auction *auction, int bidder_id, float bid_amount) {
    // Check if the bidder exists
    int bidder_index = -1;
    for (int i = 0; i < auction->num_bidders; i++) {
        if (auction->bidders[i].id == bidder_id) {
            bidder_index = i;
            break;
        }
    }
    if (bidder_index == -1) {
        return -1; // Bidder does not exist
    }

    // Check if the bid amount is valid
    if (bid_amount <= auction->current_bid || bid_amount < auction->item.reserve_price) {
        return -2; // Bid amount is too low
    }

    // Check if the bidder has enough balance
    if (bid_amount > auction->bidders[bidder_index].balance) {
        return -3; // Bidder does not have enough balance
    }

    // Place the bid
    auction->current_bid = bid_amount;
    auction->current_bidder = bidder_id;
    auction->bidders[bidder_index].balance -= bid_amount;
    return 0; // Bid placed successfully
}

// Function to end the auction
Item end_auction(Auction *auction) {
    // Check if the reserve price has been met
    if (auction->current_bid < auction->item.reserve_price) {
        return auction->item; // Reserve price not met, auction ends
    }

    // Get the highest bidder
    int highest_bidder = -1;
    float highest_bid = 0;
    for (int i = 0; i < auction->num_bidders; i++) {
        if (auction->bidders[i].id == auction->current_bidder) {
            highest_bidder = auction->bidders[i].id;
            highest_bid = auction->current_bid;
            break;
        }
    }

    // Update the item with the highest bid
    auction->item.current_bid = highest_bid;
    auction->item.highest_bidder = highest_bidder;
    return auction->item; // Auction ends, highest bidder wins
}

// Main function
int main() {
    // Create a new item
    Item item = create_item(1, "Painting", 1000);

    // Create a list of bidders
    Bidder bidders[] = {
        create_bidder(1, "John", 2000),
        create_bidder(2, "Mary", 3000),
        create_bidder(3, "Bob", 1500)
    };
    int num_bidders = sizeof(bidders) / sizeof(bidders[0]);

    // Start the auction
    Auction auction = start_auction(item, bidders, num_bidders);

    // Place some bids
    place_bid(&auction, 1, 1200);
    place_bid(&auction, 2, 1500);
    place_bid(&auction, 1, 1800);
    place_bid(&auction, 3, 1600);

    // End the auction
    Item winning_item = end_auction(&auction);

    // Print the results
    printf("Winning item: %s\n", winning_item.name);
    printf("Winning bid: %f\n", winning_item.current_bid);
    printf("Winning bidder: %d\n", winning_item.highest_bidder);

    return 0;
}