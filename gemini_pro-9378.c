//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item struct to store item details
typedef struct Item {
    int id;                 // Item ID
    char *name;             // Item name
    float reserve_price;    // Reserve price
    float current_bid;      // Current bid
    int bidder_id;          // ID of the bidder with the highest bid
} Item;

// Bidder struct to store bidder details
typedef struct Bidder {
    int id;                 // Bidder ID
    char *name;             // Bidder name
    float balance;          // Bidder's balance
} Bidder;

// Function to create a new item
Item *create_item(int id, char *name, float reserve_price) {
    Item *item = malloc(sizeof(Item));
    item->id = id;
    item->name = strdup(name);
    item->reserve_price = reserve_price;
    item->current_bid = 0;
    item->bidder_id = 0;
    return item;
}

// Function to create a new bidder
Bidder *create_bidder(int id, char *name, float balance) {
    Bidder *bidder = malloc(sizeof(Bidder));
    bidder->id = id;
    bidder->name = strdup(name);
    bidder->balance = balance;
    return bidder;
}

// Function to place a bid
void place_bid(Item *item, Bidder *bidder, float amount) {
    // Check if the bid is valid
    if (amount < item->current_bid || amount < item->reserve_price || amount > bidder->balance) {
        printf("Invalid bid.\n");
        return;
    }

    // Update the item's current bid and bidder ID
    item->current_bid = amount;
    item->bidder_id = bidder->id;

    // Deduct the bid amount from the bidder's balance
    bidder->balance -= amount;
}

// Function to print the item details
void print_item(Item *item) {
    printf("Item ID: %d\n", item->id);
    printf("Item name: %s\n", item->name);
    printf("Reserve price: %.2f\n", item->reserve_price);
    printf("Current bid: %.2f\n", item->current_bid);
    if (item->bidder_id != 0) {
        printf("Highest bidder: %d\n", item->bidder_id);
    }
    printf("\n");
}

// Function to print the bidder details
void print_bidder(Bidder *bidder) {
    printf("Bidder ID: %d\n", bidder->id);
    printf("Bidder name: %s\n", bidder->name);
    printf("Bidder balance: %.2f\n", bidder->balance);
    printf("\n");
}

// Main function
int main() {
    // Create a list of items
    Item *items[] = {
        create_item(1, "Painting", 1000),
        create_item(2, "Sculpture", 500),
        create_item(3, "Vase", 200),
    };

    // Create a list of bidders
    Bidder *bidders[] = {
        create_bidder(1, "Alice", 10000),
        create_bidder(2, "Bob", 5000),
        create_bidder(3, "Carol", 2000),
    };

    // Run the auction
    int running = 1;
    while (running) {
        // Print the list of items
        printf("Items for auction:\n");
        for (int i = 0; i < 3; i++) {
            print_item(items[i]);
        }

        // Get user input
        int choice;
        printf("Enter your choice:\n1. Place a bid\n2. Print bidder details\n3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Get the item ID and bid amount
                int item_id;
                float bid_amount;
                printf("Enter the item ID: ");
                scanf("%d", &item_id);
                printf("Enter the bid amount: ");
                scanf("%f", &bid_amount);

                // Find the item by its ID
                Item *item = NULL;
                for (int i = 0; i < 3; i++) {
                    if (items[i]->id == item_id) {
                        item = items[i];
                        break;
                    }
                }

                // Check if the item exists
                if (item == NULL) {
                    printf("Invalid item ID.\n");
                } else {
                    // Get the bidder ID
                    int bidder_id;
                    printf("Enter your bidder ID: ");
                    scanf("%d", &bidder_id);

                    // Find the bidder by its ID
                    Bidder *bidder = NULL;
                    for (int i = 0; i < 3; i++) {
                        if (bidders[i]->id == bidder_id) {
                            bidder = bidders[i];
                            break;
                        }
                    }

                    // Check if the bidder exists
                    if (bidder == NULL) {
                        printf("Invalid bidder ID.\n");
                    } else {
                        // Place the bid
                        place_bid(item, bidder, bid_amount);
                    }
                }
                break;
            case 2:
                // Get the bidder ID
                int bidder_id;
                printf("Enter your bidder ID: ");
                scanf("%d", &bidder_id);

                // Find the bidder by its ID
                Bidder *bidder = NULL;
                for (int i = 0; i < 3; i++) {
                    if (bidders[i]->id == bidder_id) {
                        bidder = bidders[i];
                        break;
                    }
                }

                // Check if the bidder exists
                if (bidder == NULL) {
                    printf("Invalid bidder ID.\n");
                } else {
                    // Print the bidder details
                    print_bidder(bidder);
                }
                break;
            case 3:
                // Quit the program
                running = 0;
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    // Free the allocated memory
    for (int i = 0; i < 3; i++) {
        free(items[i]);
        free(bidders[i]);
    }

    return 0;
}