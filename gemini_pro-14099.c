//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of items in the auction
#define MAX_ITEMS 10

// Define the maximum length of an item name
#define MAX_ITEM_NAME_LENGTH 50

// Define the maximum number of bids for each item
#define MAX_BIDS 10

// Define the data structure for an item
typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    double current_bid;
    int num_bids;
    int highest_bidder;
} Item;

// Define the data structure for an auction
typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    int current_item;
} Auction;

// Initialize the auction
void initialize_auction(Auction *auction) {
    auction->num_items = 0;
    auction->current_item = 0;
}

// Add an item to the auction
void add_item(Auction *auction, char *name, double starting_bid) {
    if (auction->num_items < MAX_ITEMS) {
        strcpy(auction->items[auction->num_items].name, name);
        auction->items[auction->num_items].current_bid = starting_bid;
        auction->items[auction->num_items].num_bids = 0;
        auction->items[auction->num_items].highest_bidder = -1;
        auction->num_items++;
    } else {
        printf("Error: Auction is full.\n");
    }
}

// Print the current item in the auction
void print_current_item(Auction *auction) {
    if (auction->current_item < auction->num_items) {
        printf("Current item: %s\n", auction->items[auction->current_item].name);
        printf("Current bid: $%.2f\n", auction->items[auction->current_item].current_bid);
        printf("Number of bids: %d\n", auction->items[auction->current_item].num_bids);
    } else {
        printf("Error: No more items in auction.\n");
    }
}

// Start the bidding process for the current item
void start_bidding(Auction *auction) {
    if (auction->current_item < auction->num_items) {
        double bid;
        int bidder;

        printf("Enter your bid (or -1 to quit): ");
        scanf("%lf", &bid);

        while (bid != -1) {
            printf("Enter your bidder number: ");
            scanf("%d", &bidder);

            if (bid > auction->items[auction->current_item].current_bid) {
                auction->items[auction->current_item].current_bid = bid;
                auction->items[auction->current_item].highest_bidder = bidder;
                auction->items[auction->current_item].num_bids++;
            } else {
                printf("Error: Bid must be higher than the current bid.\n");
            }

            printf("Enter your bid (or -1 to quit): ");
            scanf("%lf", &bid);
        }
    } else {
        printf("Error: No more items in auction.\n");
    }
}

// End the bidding process for the current item
void end_bidding(Auction *auction) {
    if (auction->current_item < auction->num_items) {
        printf("The winning bid for %s is $%.2f by bidder number %d.\n",
            auction->items[auction->current_item].name,
            auction->items[auction->current_item].current_bid,
            auction->items[auction->current_item].highest_bidder);

        auction->current_item++;
    } else {
        printf("Error: No more items in auction.\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an auction
    Auction auction;
    initialize_auction(&auction);

    // Add some items to the auction
    add_item(&auction, "Painting", 100.00);
    add_item(&auction, "Sculpture", 200.00);
    add_item(&auction, "Vase", 50.00);

    // Print the welcome message
    printf("Welcome to the digital auction!\n");

    // Run the auction
    while (auction.current_item < auction.num_items) {
        // Print the current item
        print_current_item(&auction);

        // Start the bidding process
        start_bidding(&auction);

        // End the bidding process
        end_bidding(&auction);
    }

    // Print the goodbye message
    printf("Thank you for participating in the digital auction!\n");

    return 0;
}