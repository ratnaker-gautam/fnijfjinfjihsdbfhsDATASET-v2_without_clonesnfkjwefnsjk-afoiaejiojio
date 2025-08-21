//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Data structures
typedef struct Item {
    int id;
    char *name;
    char *description;
    float starting_price;
    float current_bid;
    int highest_bidder;
    int is_sold;
} Item;

typedef struct Bid {
    int id;
    int item_id;
    float amount;
    int bidder_id;
    time_t timestamp;
} Bid;

typedef struct Bidder {
    int id;
    char *name;
    float balance;
} Bidder;

// Global variables
Item items[100];  // Maximum of 100 items
Bid bids[1000];  // Maximum of 1000 bids
Bidder bidders[100];  // Maximum of 100 bidders
int num_items = 0;
int num_bids = 0;
int num_bidders = 0;

// Function prototypes
void add_item(char *name, char *description, float starting_price);
void add_bid(int item_id, float amount, int bidder_id);
void add_bidder(char *name, float balance);
void print_items();
void print_bids();
void print_bidders();
void start_auction();

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Add some sample items
    add_item("Cyberpunk 2077", "The most anticipated game of the year!", 59.99);
    add_item("Tesla Model S", "The electric car of the future!", 79990.00);
    add_item("iPhone 12 Pro Max", "The latest and greatest smartphone from Apple!", 1099.00);

    // Add some sample bidders
    add_bidder("John Doe", 1000.00);
    add_bidder("Jane Smith", 5000.00);
    add_bidder("Elon Musk", 1000000.00);

    // Print the items, bids, and bidders
    print_items();
    print_bids();
    print_bidders();

    // Start the auction
    start_auction();

    return 0;
}

// Function definitions
void add_item(char *name, char *description, float starting_price) {
    items[num_items].id = num_items + 1;
    items[num_items].name = strdup(name);
    items[num_items].description = strdup(description);
    items[num_items].starting_price = starting_price;
    items[num_items].current_bid = starting_price;
    items[num_items].highest_bidder = 0;
    items[num_items].is_sold = 0;
    num_items++;
}

void add_bid(int item_id, float amount, int bidder_id) {
    bids[num_bids].id = num_bids + 1;
    bids[num_bids].item_id = item_id;
    bids[num_bids].amount = amount;
    bids[num_bids].bidder_id = bidder_id;
    bids[num_bids].timestamp = time(NULL);
    num_bids++;

    // Update the current bid and highest bidder for the item
    Item *item = &items[item_id - 1];
    if (amount > item->current_bid) {
        item->current_bid = amount;
        item->highest_bidder = bidder_id;
    }
}

void add_bidder(char *name, float balance) {
    bidders[num_bidders].id = num_bidders + 1;
    bidders[num_bidders].name = strdup(name);
    bidders[num_bidders].balance = balance;
    num_bidders++;
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        Item item = items[i];
        printf("%d. %s (%s) - Starting price: $%.2f\n", item.id, item.name, item.description, item.starting_price);
    }
    printf("\n");
}

void print_bids() {
    printf("Bids:\n");
    for (int i = 0; i < num_bids; i++) {
        Bid bid = bids[i];
        printf("%d. Item %d: $%.2f from bidder %d (%s)\n", bid.id, bid.item_id, bid.amount, bid.bidder_id, bidders[bid.bidder_id - 1].name);
    }
    printf("\n");
}

void print_bidders() {
    printf("Bidders:\n");
    for (int i = 0; i < num_bidders; i++) {
        Bidder bidder = bidders[i];
        printf("%d. %s ($%.2f)\n", bidder.id, bidder.name, bidder.balance);
    }
    printf("\n");
}

void start_auction() {
    // Loop until all items are sold
    while (1) {
        // Get the current time
        time_t now = time(NULL);

        // Check if any items have ended
        for (int i = 0; i < num_items; i++) {
            Item item = items[i];

            // If the item has ended, mark it as sold and print the winner
            if (item.is_sold == 0 && now > item.starting_price + 600) {
                item.is_sold = 1;
                printf("Item %d (%s) sold to bidder %d (%s) for $%.2f\n", item.id, item.name, item.highest_bidder, bidders[item.highest_bidder - 1].name, item.current_bid);
            }
        }

        // Check if there are any new bids
        for (int i = 0; i < num_bids; i++) {
            Bid bid = bids[i];

            // If the bid is new, add it to the list and update the current bid and highest bidder for the item
            if (bid.timestamp + 600 > now) {
                add_bid(bid.item_id, bid.amount, bid.bidder_id);
            }
        }

        // Sleep for 1 second
        sleep(1);
    }
}