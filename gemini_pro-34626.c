//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: multivariable
/* Digital Auction System */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define the maximum number of items and bids */
#define MAX_ITEMS 100
#define MAX_BIDS 1000

/* Define the structure of an item */
typedef struct item {
    int id;
    char name[50];
    char description[100];
    float starting_price;
    float current_price;
    int num_bids;
} item_t;

/* Define the structure of a bid */
typedef struct bid {
    int id;
    int item_id;
    float amount;
} bid_t;

/* Declare the arrays of items and bids */
item_t items[MAX_ITEMS];
bid_t bids[MAX_BIDS];

/* Declare the number of items and bids */
int num_items = 0;
int num_bids = 0;

/* Function to add an item to the auction */
void add_item(int id, char *name, char *description, float starting_price) {
    items[num_items].id = id;
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    items[num_items].starting_price = starting_price;
    items[num_items].current_price = starting_price;
    items[num_items].num_bids = 0;
    num_items++;
}

/* Function to add a bid to the auction */
void add_bid(int id, int item_id, float amount) {
    bids[num_bids].id = id;
    bids[num_bids].item_id = item_id;
    bids[num_bids].amount = amount;
    num_bids++;

    /* Update the current price of the item */
    items[item_id - 1].current_price = amount;
    items[item_id - 1].num_bids++;
}

/* Function to print the list of items */
void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("Item %d:\n", items[i].id);
        printf("Name: %s\n", items[i].name);
        printf("Description: %s\n", items[i].description);
        printf("Starting price: %.2f\n", items[i].starting_price);
        printf("Current price: %.2f\n", items[i].current_price);
        printf("Number of bids: %d\n\n", items[i].num_bids);
    }
}

/* Function to print the list of bids */
void print_bids() {
    printf("Bids:\n");
    for (int i = 0; i < num_bids; i++) {
        printf("Bid %d:\n", bids[i].id);
        printf("Item ID: %d\n", bids[i].item_id);
        printf("Amount: %.2f\n\n", bids[i].amount);
    }
}

/* Function to find the winner of an auction */
int find_winner(int item_id) {
    float max_bid = -1.0;
    int winner_id = -1;

    for (int i = 0; i < num_bids; i++) {
        if (bids[i].item_id == item_id && bids[i].amount > max_bid) {
            max_bid = bids[i].amount;
            winner_id = bids[i].id;
        }
    }

    return winner_id;
}

/* Main function */
int main() {
    /* Add some items to the auction */
    add_item(1, "iPhone 12", "The latest iPhone with a beautiful display and powerful processor.", 999.00);
    add_item(2, "MacBook Air", "A thin and light laptop with a long battery life.", 999.00);
    add_item(3, "Apple Watch Series 6", "A smartwatch with a variety of health and fitness features.", 399.00);

    /* Add some bids to the auction */
    add_bid(1, 1, 1000.00);
    add_bid(2, 1, 1100.00);
    add_bid(3, 2, 1050.00);
    add_bid(4, 3, 400.00);

    /* Print the list of items */
    print_items();

    /* Print the list of bids */
    print_bids();

    /* Find the winner of each auction */
    int winner_id1 = find_winner(1);
    int winner_id2 = find_winner(2);
    int winner_id3 = find_winner(3);

    /* Print the winners */
    printf("The winner of the iPhone 12 is Bidder %d.\n", winner_id1);
    printf("The winner of the MacBook Air is Bidder %d.\n", winner_id2);
    printf("The winner of the Apple Watch Series 6 is Bidder %d.\n", winner_id3);

    return 0;
}