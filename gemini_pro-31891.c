//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store item details
typedef struct Item {
    int id;
    char name[50];
    float reserve_price;
    float current_bid;
    int highest_bidder_id;
} Item;

// Structure to store bidder details
typedef struct Bidder {
    int id;
    char name[50];
    float balance;
} Bidder;

// Function to create a new item
Item* create_item(int id, char* name, float reserve_price) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->id = id;
    strcpy(item->name, name);
    item->reserve_price = reserve_price;
    item->current_bid = 0.0;
    item->highest_bidder_id = -1;
    return item;
}

// Function to create a new bidder
Bidder* create_bidder(int id, char* name, float balance) {
    Bidder* bidder = (Bidder*)malloc(sizeof(Bidder));
    bidder->id = id;
    strcpy(bidder->name, name);
    bidder->balance = balance;
    return bidder;
}

// Function to add an item to the auction
void add_item(Item* item, Item** items, int* num_items) {
    items[*num_items] = item;
    (*num_items)++;
}

// Function to add a bidder to the auction
void add_bidder(Bidder* bidder, Bidder** bidders, int* num_bidders) {
    bidders[*num_bidders] = bidder;
    (*num_bidders)++;
}

// Function to place a bid
void place_bid(int bidder_id, int item_id, float bid_amount, Item** items, Bidder** bidders, int num_items, int num_bidders) {
    // Check if the bidder has enough balance
    if (bid_amount > bidders[bidder_id]->balance) {
        printf("Sorry, you do not have enough balance to place this bid.\n");
        return;
    }

    // Check if the bid is higher than the current bid
    if (bid_amount <= items[item_id]->current_bid) {
        printf("Sorry, your bid is not higher than the current bid.\n");
        return;
    }

    // Check if the bid meets the reserve price
    if (bid_amount < items[item_id]->reserve_price) {
        printf("Sorry, your bid does not meet the reserve price.\n");
        return;
    }

    // Update the current bid and the highest bidder
    items[item_id]->current_bid = bid_amount;
    items[item_id]->highest_bidder_id = bidder_id;

    // Deduct the bid amount from the bidder's balance
    bidders[bidder_id]->balance -= bid_amount;

    printf("Your bid has been placed successfully!\n");
}

// Function to close the auction
void close_auction(Item** items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        if (items[i]->current_bid >= items[i]->reserve_price) {
            printf("Item %s sold to bidder %d for $%.2f\n", items[i]->name, items[i]->highest_bidder_id, items[i]->current_bid);
        } else {
            printf("Item %s did not sell.\n", items[i]->name);
        }
    }
}

// Main function
int main() {
    // Create some items
    Item* item1 = create_item(1, "Painting", 100.0);
    Item* item2 = create_item(2, "Sculpture", 200.0);
    Item* item3 = create_item(3, "Vase", 50.0);

    // Create some bidders
    Bidder* bidder1 = create_bidder(1, "John", 500.0);
    Bidder* bidder2 = create_bidder(2, "Mary", 300.0);
    Bidder* bidder3 = create_bidder(3, "Bob", 200.0);

    // Add the items and bidders to the auction
    Item* items[] = {item1, item2, item3};
    int num_items = 3;
    Bidder* bidders[] = {bidder1, bidder2, bidder3};
    int num_bidders = 3;

    // Place some bids
    place_bid(1, 0, 110.0, items, bidders, num_items, num_bidders);
    place_bid(2, 1, 210.0, items, bidders, num_items, num_bidders);
    place_bid(3, 2, 60.0, items, bidders, num_items, num_bidders);

    // Close the auction
    close_auction(items, num_items);

    return 0;
}