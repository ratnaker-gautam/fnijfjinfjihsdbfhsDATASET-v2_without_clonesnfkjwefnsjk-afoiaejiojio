//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDS 100
#define MAX_USER_LENGTH 50
#define MAX_ITEM_LENGTH 100

typedef struct {
    char user[MAX_USER_LENGTH];
    float amount;
} Bid;

typedef struct {
    char item[MAX_ITEM_LENGTH];
    Bid bids[MAX_BIDS];
    int bid_count;
} Auction;

void createAuction(Auction *auction, const char *item) {
    strcpy(auction->item, item);
    auction->bid_count = 0;
    printf("Auction created for item: %s\n", item);
}

void placeBid(Auction *auction, const char *user, float amount) {
    if (auction->bid_count >= MAX_BIDS) {
        printf("Maximum number of bids reached for auction of %s.\n", auction->item);
        return;
    }
    if (auction->bid_count == 0 || amount > auction->bids[auction->bid_count - 1].amount) {
        strcpy(auction->bids[auction->bid_count].user, user);
        auction->bids[auction->bid_count].amount = amount;
        auction->bid_count++;
        printf("Bid placed by %s for %.2f on item: %s\n", user, amount, auction->item);
    } else {
        printf("Bid amount must be higher than the current highest bid of %.2f\n", auction->bids[auction->bid_count - 1].amount);
    }
}

void displayHighestBid(const Auction *auction) {
    if (auction->bid_count == 0) {
        printf("No bids placed for auction of %s yet.\n", auction->item);
    } else {
        printf("Current highest bid for %s: %s bid %.2f\n",
               auction->item,
               auction->bids[auction->bid_count - 1].user,
               auction->bids[auction->bid_count - 1].amount);
    }
}

int main() {
    Auction auction;
    int choice;
    char user[MAX_USER_LENGTH];
    float amount;

    createAuction(&auction, "Vintage Painting");

    while (1) {
        printf("\nDigital Auction System Menu:\n");
        printf("1. Place a Bid\n");
        printf("2. View Highest Bid\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", user);
                printf("Enter your bid amount: ");
                scanf("%f", &amount);
                placeBid(&auction, user, amount);
                break;
            case 2:
                displayHighestBid(&auction);
                break;
            case 3:
                printf("Exiting the auction. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}