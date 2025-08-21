//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    char name[50];
    int price;
} Item;

typedef struct {
    char name[50];
    int amount;
} Bid;

int main() {
    // Initialize the auction system
    Item items[MAX_ITEMS];
    Bid bids[MAX_BIDS];
    int num_items = 0;
    int num_bids = 0;

    // Add some items to the auction
    strcpy(items[num_items].name, "Painting");
    items[num_items].price = 100;
    num_items++;

    strcpy(items[num_items].name, "Sculpture");
    items[num_items].price = 200;
    num_items++;

    strcpy(items[num_items].name, "Vase");
    items[num_items].price = 300;
    num_items++;

    // Start the auction
    while (1) {
        // Print the list of items
        printf("Current items for auction:\n");
        for (int i = 0; i < num_items; i++) {
            printf("%s: %d\n", items[i].name, items[i].price);
        }

        // Get the next bid
        char name[50];
        int amount;
        printf("Enter your name: ");
        scanf("%s", name);

        printf("Enter your bid: ");
        scanf("%d", &amount);

        // Add the bid to the list of bids
        strcpy(bids[num_bids].name, name);
        bids[num_bids].amount = amount;
        num_bids++;

        // Check if the bid is the highest bid for any item
        int highest_bid = 0;
        char highest_bidder[50];
        for (int i = 0; i < num_items; i++) {
            for (int j = 0; j < num_bids; j++) {
                if (strcmp(items[i].name, bids[j].name) == 0 && bids[j].amount > highest_bid) {
                    highest_bid = bids[j].amount;
                    strcpy(highest_bidder, bids[j].name);
                }
            }
        }

        // If the bid is the highest bid, update the price of the item
        if (highest_bid > 0) {
            for (int i = 0; i < num_items; i++) {
                if (strcmp(items[i].name, highest_bidder) == 0) {
                    items[i].price = highest_bid;
                }
            }
        }

        // Check if the auction is over
        int all_items_sold = 1;
        for (int i = 0; i < num_items; i++) {
            if (items[i].price == 0) {
                all_items_sold = 0;
            }
        }

        if (all_items_sold) {
            printf("The auction is over!\n");
            break;
        }
    }

    // Print the final list of items and their prices
    printf("Final list of items and their prices:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d\n", items[i].name, items[i].price);
    }

    return 0;
}