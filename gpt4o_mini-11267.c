//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_BIDS 5

typedef struct {
    char item_name[50];
    float starting_price;
    float current_price;
    int bids_count;
    char highest_bidder[50];
} AuctionItem;

void display_items(AuctionItem items[], int count) {
    printf("Items available for bidding:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s - Starting Price: $%.2f - Current Price: $%.2f\n",
               i + 1, items[i].item_name, items[i].starting_price,
               items[i].current_price);
    }
}

void place_bid(AuctionItem *item, char *bidder_name, float bid_amount) {
    if (bid_amount > item->current_price) {
        item->current_price = bid_amount;
        strcpy(item->highest_bidder, bidder_name);
        item->bids_count++;
        printf("Bid placed successfully by %s for item '%s' at $%.2f.\n",
               bidder_name, item->item_name, bid_amount);
    } else {
        printf("Bid amount must be higher than the current price of $%.2f.\n",
               item->current_price);
    }
}

void auction_menu(AuctionItem items[], int item_count) {
    int choice;
    char bidder_name[50];
    float bid_amount;

    do {
        display_items(items, item_count);
        printf("Enter the item number to bid on (0 to exit): ");
        scanf("%d", &choice);
        
        if (choice < 1 || choice > item_count) {
            if (choice != 0) {
                printf("Invalid choice! Please select a valid item number.\n");
            }
            continue;
        }

        printf("Enter your name: ");
        scanf("%s", bidder_name);
        printf("Enter your bid amount: $");
        scanf("%f", &bid_amount);

        place_bid(&items[choice - 1], bidder_name, bid_amount);

    } while (choice != 0);
}

int main() {
    AuctionItem items[MAX_ITEMS] = {
        {"Vintage Clock", 50.0, 50.0, 0, ""},
        {"Antique Vase", 30.0, 30.0, 0, ""},
        {"Classic Car Model", 100.0, 100.0, 0, ""},
        {"Collectible Coins", 25.0, 25.0, 0, ""},
        {"Artwork Painting", 150.0, 150.0, 0, ""}
    };

    int total_items = 5;

    printf("Welcome to the Digital Auction System!\n");
    auction_menu(items, total_items);

    printf("Thank you for participating in the auction.\n");
    printf("Final results:\n");
    for (int i = 0; i < total_items; i++) {
        printf("%s - Final Price: $%.2f (Highest Bidder: %s)\n", 
               items[i].item_name, items[i].current_price, 
               items[i].highest_bidder[0] ? items[i].highest_bidder : "No bids");
    }

    return 0;
}