//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10
#define MAX_BIDDERS 100

typedef struct {
    int id;
    char name[50];
    int balance;
} Bidder;

typedef struct {
    int id;
    char name[50];
    int starting_price;
    int current_price;
    int highest_bidder_id;
} Item;

Bidder bidders[MAX_BIDDERS];
Item items[MAX_ITEMS];
int num_bidders;
int num_items;

void initialize_auction() {
    // Initialize bidders.
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].id = i;
        sprintf(bidders[i].name, "Bidder %d", i);
        bidders[i].balance = 1000;
    }

    // Initialize items.
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i;
        sprintf(items[i].name, "Item %d", i);
        items[i].starting_price = rand() % 1000;
        items[i].current_price = items[i].starting_price;
        items[i].highest_bidder_id = -1;
    }

    // Set number of bidders and items.
    num_bidders = MAX_BIDDERS;
    num_items = MAX_ITEMS;
}

void print_bidders() {
    printf("Bidders:\n");
    for (int i = 0; i < num_bidders; i++) {
        printf("%d. %s (balance: %d)\n", bidders[i].id, bidders[i].name, bidders[i].balance);
    }
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s (starting price: %d, current price: %d, highest bidder: %d)\n", items[i].id, items[i].name, items[i].starting_price, items[i].current_price, items[i].highest_bidder_id);
    }
}

int get_bidder_index_by_id(int id) {
    for (int i = 0; i < num_bidders; i++) {
        if (bidders[i].id == id) {
            return i;
        }
    }
    return -1;
}

int get_item_index_by_id(int id) {
    for (int i = 0; i < num_items; i++) {
        if (items[i].id == id) {
            return i;
        }
    }
    return -1;
}

int place_bid(int bidder_id, int item_id, int bid_amount) {
    // Check if bidder exists.
    int bidder_index = get_bidder_index_by_id(bidder_id);
    if (bidder_index == -1) {
        printf("Error: Bidder with ID %d does not exist.\n", bidder_id);
        return -1;
    }

    // Check if item exists.
    int item_index = get_item_index_by_id(item_id);
    if (item_index == -1) {
        printf("Error: Item with ID %d does not exist.\n", item_id);
        return -1;
    }

    // Check if bid amount is valid.
    if (bid_amount <= items[item_index].current_price) {
        printf("Error: Bid amount must be greater than the current price.\n");
        return -1;
    }

    // Check if bidder has enough balance.
    if (bid_amount > bidders[bidder_index].balance) {
        printf("Error: Bidder does not have enough balance.\n");
        return -1;
    }

    // Update item's current price and highest bidder.
    items[item_index].current_price = bid_amount;
    items[item_index].highest_bidder_id = bidder_id;

    // Deduct bid amount from bidder's balance.
    bidders[bidder_index].balance -= bid_amount;

    return 0;
}

int main() {
    // Initialize the auction.
    initialize_auction();

    // Print the initial state of the auction.
    print_bidders();
    print_items();

    // Get a bid from a bidder for an item.
    int bidder_id, item_id, bid_amount;
    printf("Enter bidder ID: ");
    scanf("%d", &bidder_id);
    printf("Enter item ID: ");
    scanf("%d", &item_id);
    printf("Enter bid amount: ");
    scanf("%d", &bid_amount);

    // Place the bid.
    int result = place_bid(bidder_id, item_id, bid_amount);

    // Check if the bid was successful.
    if (result == 0) {
        printf("Bid successful.\n");
    } else {
        printf("Bid failed.\n");
    }

    // Print the final state of the auction.
    print_bidders();
    print_items();

    return 0;
}