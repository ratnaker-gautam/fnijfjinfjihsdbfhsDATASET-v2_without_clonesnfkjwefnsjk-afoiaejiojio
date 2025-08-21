//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 5
#define NAME_LEN 50

typedef struct {
    char itemName[NAME_LEN];
    float startingPrice;
    float currentHighestBid;
    char highestBidder[NAME_LEN];
} AuctionItem;

typedef struct {
    char name[NAME_LEN];
    float funds;
} Bidder;

// Function prototypes
void displayItems(AuctionItem *items, int itemCount);
void placeBid(AuctionItem *item, Bidder *bidder);
void displayBidSummary(AuctionItem *items, int itemCount);

int main() {
    AuctionItem items[MAX_ITEMS] = {
        {"Cool Gadget", 50.0, 50.0, "None"},
        {"Handcrafted Vase", 20.0, 20.0, "None"},
        {"Vintage Clock", 30.0, 30.0, "None"},
        {"Funky Mug", 10.0, 10.0, "None"},
        {"Unique Artwork", 100.0, 100.0, "None"}
    };

    Bidder bidders[MAX_BIDDERS];
    strcpy(bidders[0].name, "Alice");
    bidders[0].funds = 100.0;
    strcpy(bidders[1].name, "Bob");
    bidders[1].funds = 80.0;
    strcpy(bidders[2].name, "Charlie");
    bidders[2].funds = 150.0;
    strcpy(bidders[3].name, "Diana");
    bidders[3].funds = 70.0;
    strcpy(bidders[4].name, "Edward");
    bidders[4].funds = 200.0;

    int itemCount = 5; // Total number of auction items
    int bidderCount = 5; // Total number of bidders
    int choice;

    printf("🎉 Welcome to the Happy Auction System! 🎉\n");

    while (1) {
        printf("\n--- Auction Menu ---\n");
        printf("1. View Auction Items\n");
        printf("2. Place a Bid\n");
        printf("3. View Bid Summary\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayItems(items, itemCount);
                break;
            case 2: {
                char bidderName[NAME_LEN];
                printf("Enter your name: ");
                scanf("%s", bidderName);

                Bidder *currentBidder = NULL;
                for (int i = 0; i < bidderCount; i++) {
                    if (strcmp(bidders[i].name, bidderName) == 0) {
                        currentBidder = &bidders[i];
                        break;
                    }
                }

                if (currentBidder == NULL) {
                    printf("Bidder not found! Please try again.\n");
                    break;
                }

                int itemIndex;
                printf("Select an item to bid on (0-%d): ", itemCount - 1);
                scanf("%d", &itemIndex);
                if (itemIndex < 0 || itemIndex >= itemCount) {
                    printf("Invalid item selection! Please try again.\n");
                    break;
                }

                placeBid(&items[itemIndex], currentBidder);
                break;
            }
            case 3:
                displayBidSummary(items, itemCount);
                break;
            case 4:
                printf("Thank you for participating in the Happy Auction! Goodbye! 😊\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }

    return 0;
}

void displayItems(AuctionItem *items, int itemCount) {
    printf("\n--- Available Auction Items ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d) %s - Starting Price: $%.2f, Current Highest Bid: $%.2f", 
               i, items[i].itemName, items[i].startingPrice, items[i].currentHighestBid);
        if (strcmp(items[i].highestBidder, "None") != 0) {
            printf(", Highest Bidder: %s", items[i].highestBidder);
        }
        printf("\n");
    }
}

void placeBid(AuctionItem *item, Bidder *bidder) {
    float bidAmount;
    printf("Current highest bid for '%s' is $%.2f\n", item->itemName, item->currentHighestBid);
    printf("Enter your bid amount: $");
    scanf("%f", &bidAmount);

    if (bidAmount <= item->currentHighestBid) {
        printf("Your bid must be higher than the current highest bid!\n");
        return;
    }
    if (bidAmount > bidder->funds) {
        printf("You do not have enough funds to place this bid!\n");
        return;
    }

    // Update auction details
    item->currentHighestBid = bidAmount;
    strcpy(item->highestBidder, bidder->name);
    bidder->funds -= bidAmount;

    printf("Congratulations %s! Your bid of $%.2f on '%s' is successful! 🎉\n", 
           bidder->name, bidAmount, item->itemName);
}

void displayBidSummary(AuctionItem *items, int itemCount) {
    printf("\n--- Auction Bid Summary ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("Item: %s, Current Highest Bid: $%.2f, Highest Bidder: %s\n", 
               items[i].itemName, items[i].currentHighestBid, items[i].highestBidder);
    }
}