//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items and bids
#define MAX_ITEMS 100
#define MAX_BIDS 1000

// Define the structure of an item
typedef struct item {
    int id;
    char name[50];
    float starting_price;
    float current_price;
    int highest_bidder_id;
} item;

// Define the structure of a bid
typedef struct bid {
    int id;
    int item_id;
    int bidder_id;
    float amount;
} bid;

// Define the global variables
item items[MAX_ITEMS];
bid bids[MAX_BIDS];
int num_items = 0;
int num_bids = 0;

// Function to add an item to the auction
void add_item(int id, char *name, float starting_price) {
    items[num_items].id = id;
    strcpy(items[num_items].name, name);
    items[num_items].starting_price = starting_price;
    items[num_items].current_price = starting_price;
    items[num_items].highest_bidder_id = -1;
    num_items++;
}

// Function to add a bid to the auction
void add_bid(int id, int item_id, int bidder_id, float amount) {
    bids[num_bids].id = id;
    bids[num_bids].item_id = item_id;
    bids[num_bids].bidder_id = bidder_id;
    bids[num_bids].amount = amount;
    num_bids++;

    // Update the current price of the item
    items[item_id].current_price = amount;

    // Update the highest bidder id of the item
    items[item_id].highest_bidder_id = bidder_id;
}

// Function to print the details of an item
void print_item(item item) {
    printf("Item ID: %d\n", item.id);
    printf("Item Name: %s\n", item.name);
    printf("Starting Price: %.2f\n", item.starting_price);
    printf("Current Price: %.2f\n", item.current_price);
    printf("Highest Bidder ID: %d\n", item.highest_bidder_id);
}

// Function to print the details of all items
void print_all_items() {
    for (int i = 0; i < num_items; i++) {
        print_item(items[i]);
        printf("\n");
    }
}

// Function to print the details of a bid
void print_bid(bid bid) {
    printf("Bid ID: %d\n", bid.id);
    printf("Item ID: %d\n", bid.item_id);
    printf("Bidder ID: %d\n", bid.bidder_id);
    printf("Amount: %.2f\n", bid.amount);
}

// Function to print the details of all bids
void print_all_bids() {
    for (int i = 0; i < num_bids; i++) {
        print_bid(bids[i]);
        printf("\n");
    }
}

// Function to start the auction
void start_auction() {
    // Print the details of all items
    print_all_items();

    // Start a loop to accept bids
    while (1) {
        // Get the bid details from the user
        int item_id, bidder_id;
        float amount;
        printf("Enter the item ID: ");
        scanf("%d", &item_id);
        printf("Enter the bidder ID: ");
        scanf("%d", &bidder_id);
        printf("Enter the amount: ");
        scanf("%f", &amount);

        // Add the bid to the auction
        add_bid(num_bids, item_id, bidder_id, amount);

        // Check if the bid is the highest bid for the item
        if (bids[num_bids - 1].amount > items[item_id].current_price) {
            // Update the current price of the item
            items[item_id].current_price = bids[num_bids - 1].amount;

            // Update the highest bidder id of the item
            items[item_id].highest_bidder_id = bids[num_bids - 1].bidder_id;
        }

        // Print the details of all bids
        print_all_bids();

        // Check if the user wants to continue bidding
        char choice;
        printf("Do you want to continue bidding? (y/n) ");
        scanf(" %c", &choice);
        if (choice == 'n') {
            break;
        }
    }
}

// Function to end the auction
void end_auction() {
    // Print the details of the winning bids
    for (int i = 0; i < num_items; i++) {
        if (items[i].highest_bidder_id != -1) {
            printf("Item ID: %d\n", items[i].id);
            printf("Item Name: %s\n", items[i].name);
            printf("Winning Bidder ID: %d\n", items[i].highest_bidder_id);
            printf("Winning Bid Amount: %.2f\n", items[i].current_price);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Add some items to the auction
    add_item(1, "iPhone 13 Pro Max", 1000.00);
    add_item(2, "MacBook Pro 14-inch", 2000.00);
    add_item(3, "iPad Pro 12.9-inch", 1500.00);

    // Start the auction
    start_auction();

    // End the auction
    end_auction();

    return 0;
}