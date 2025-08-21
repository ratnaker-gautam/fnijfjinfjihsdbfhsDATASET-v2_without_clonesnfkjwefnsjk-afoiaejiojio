//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50
#define BIDDER_NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float current_bid;
    char highest_bidder[BIDDER_NAME_LENGTH];
} AuctionItem;

void displayItems(AuctionItem items[], int count) {
    printf("\nCurrent Auction Items:\n");
    for (int i = 0; i < count; i++) {
        printf("Item %d: %s\n", i + 1, items[i].name);
        printf("Current Bid: $%.2f by %s\n", items[i].current_bid, items[i].highest_bidder);
    }
    printf("\n");
}

void placeBid(AuctionItem *item) {
    float new_bid;
    char bidder_name[BIDDER_NAME_LENGTH];

    printf("Enter your name: ");
    scanf("%s", bidder_name);
    printf("Enter your new bid for %s (current bid: $%.2f): ", item->name, item->current_bid);
    scanf("%f", &new_bid);

    if (new_bid > item->current_bid) {
        item->current_bid = new_bid;
        strncpy(item->highest_bidder, bidder_name, BIDDER_NAME_LENGTH);
        printf("Bid placed successfully!\n");
    } else {
        printf("Your bid must be higher than the current bid.\n");
    }
}

void auctionSystem(AuctionItem items[], int *item_count) {
    int choice;
    
    while (1) {
        printf("\nWelcome to the Digital Auction System\n");
        printf("1. Display Auction Items\n");
        printf("2. Place a Bid\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayItems(items, *item_count);
                break;

            case 2: {
                int item_index;
                printf("Enter the item number to place a bid (1 to %d): ", *item_count);
                scanf("%d", &item_index);
                if (item_index > 0 && item_index <= *item_count) {
                    placeBid(&items[item_index - 1]);
                } else {
                    printf("Invalid item number.\n");
                }
                break;
            }

            case 3:
                printf("Exiting the auction system. Goodbye!\n");
                return;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    AuctionItem items[MAX_ITEMS];
    int item_count = 0;

    // Adding sample auction items
    strcpy(items[item_count].name, "Vintage Vase");
    items[item_count].current_bid = 50.00;
    strcpy(items[item_count].highest_bidder, "None");
    item_count++;

    strcpy(items[item_count].name, "Rare Coin");
    items[item_count].current_bid = 100.00;
    strcpy(items[item_count].highest_bidder, "None");
    item_count++;

    strcpy(items[item_count].name, "Antique Clock");
    items[item_count].current_bid = 75.00;
    strcpy(items[item_count].highest_bidder, "None");
    item_count++;

    // Start the auction system
    auctionSystem(items, &item_count);

    return 0;
}