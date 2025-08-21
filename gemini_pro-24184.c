//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an item for auction
typedef struct {
    int id;             // Unique identifier for the item
    char *name;         // Name of the item
    float reserve_price; // The minimum price the seller is willing to accept
    float current_bid;  // The current highest bid
    int bidder_id;      // The ID of the current highest bidder
} Item;

// Structure to represent a bidder
typedef struct {
    int id;          // Unique identifier for the bidder
    char *name;      // Name of the bidder
    float balance;   // The bidder's current balance
} Bidder;

// Structure to represent an auction
typedef struct {
    Item *items;              // Array of items for auction
    int num_items;            // Number of items for auction
    Bidder *bidders;           // Array of bidders
    int num_bidders;          // Number of bidders
    int current_item_index;   // Index of the current item being auctioned
} Auction;

// Function to create a new auction
Auction *create_auction(int num_items, int num_bidders) {
    Auction *auction = malloc(sizeof(Auction));
    auction->items = malloc(sizeof(Item) * num_items);
    auction->bidders = malloc(sizeof(Bidder) * num_bidders);
    auction->num_items = num_items;
    auction->num_bidders = num_bidders;
    auction->current_item_index = 0;
    return auction;
}

// Function to add an item to the auction
void add_item(Auction *auction, Item item) {
    auction->items[auction->current_item_index++] = item;
}

// Function to add a bidder to the auction
void add_bidder(Auction *auction, Bidder bidder) {
    auction->bidders[auction->num_bidders++] = bidder;
}

// Function to start the auction
void start_auction(Auction *auction) {
    while (auction->current_item_index < auction->num_items) {
        // Get the current item being auctioned
        Item item = auction->items[auction->current_item_index];

        // Print the item information
        printf("Item %d: %s (reserve price: %.2f)\n", item.id, item.name, item.reserve_price);

        // Get bids from the bidders
        for (int i = 0; i < auction->num_bidders; i++) {
            Bidder bidder = auction->bidders[i];
            float bid;

            // Check if the bidder has enough balance to bid
            if (bidder.balance < item.current_bid) {
                printf("%s does not have enough balance to bid.\n", bidder.name);
                continue;
            }

            // Get the bid from the bidder
            printf("%s, enter your bid: ", bidder.name);
            scanf("%f", &bid);

            // Check if the bid is valid
            if (bid < item.current_bid) {
                printf("Invalid bid. The bid must be greater than the current bid.\n");
                i--;
                continue;
            }

            // Update the current bid and bidder
            item.current_bid = bid;
            item.bidder_id = bidder.id;
        }

        // Check if the reserve price has been met
        if (item.current_bid >= item.reserve_price) {
            // The reserve price has been met. The item has been sold.
            printf("Item %d sold to %s for %.2f.\n", item.id, auction->bidders[item.bidder_id - 1].name, item.current_bid);

            // Update the bidder's balance
            auction->bidders[item.bidder_id - 1].balance -= item.current_bid;
        } else {
            // The reserve price has not been met. The item has not been sold.
            printf("Item %d not sold.\n", item.id);
        }

        // Move on to the next item
        auction->current_item_index++;
    }
}

// Function to print the results of the auction
void print_results(Auction *auction) {
    for (int i = 0; i < auction->num_items; i++) {
        Item item = auction->items[i];

        // Check if the item was sold
        if (item.bidder_id != 0) {
            printf("Item %d sold to %s for %.2f.\n", item.id, auction->bidders[item.bidder_id - 1].name, item.current_bid);
        } else {
            printf("Item %d not sold.\n", item.id);
        }
    }
}

// Main function
int main() {
    // Create an auction with 3 items and 4 bidders
    Auction *auction = create_auction(3, 4);

    // Add items to the auction
    Item item1 = {1, "iPhone 12", 1000.0, 0.0, 0};
    Item item2 = {2, "MacBook Air", 1200.0, 0.0, 0};
    Item item3 = {3, "iPad Pro", 800.0, 0.0, 0};
    add_item(auction, item1);
    add_item(auction, item2);
    add_item(auction, item3);

    // Add bidders to the auction
    Bidder bidder1 = {1, "Alice", 2000.0};
    Bidder bidder2 = {2, "Bob", 1500.0};
    Bidder bidder3 = {3, "Carol", 1800.0};
    Bidder bidder4 = {4, "Dave", 1000.0};
    add_bidder(auction, bidder1);
    add_bidder(auction, bidder2);
    add_bidder(auction, bidder3);
    add_bidder(auction, bidder4);

    // Start the auction
    start_auction(auction);

    // Print the results of the auction
    print_results(auction);

    return 0;
}