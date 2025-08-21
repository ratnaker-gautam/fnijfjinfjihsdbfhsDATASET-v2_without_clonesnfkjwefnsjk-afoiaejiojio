//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_BIDDERS 10
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float bidAmount;
} Bidder;

typedef struct {
    char item[MAX_ITEM_LENGTH];
    float startingPrice;
    int auctionActive;
    Bidder bidders[MAX_BIDDERS];
    int numberOfBidders;
} Auction;

void initializeAuction(Auction *auction, const char *item, float startingPrice) {
    strcpy(auction->item, item);
    auction->startingPrice = startingPrice;
    auction->auctionActive = 1;
    auction->numberOfBidders = 0;
}

void displayAuctionStatus(Auction *auction) {
    printf("\nItem: %s\n", auction->item);
    printf("Starting Price: $%.2f\n", auction->startingPrice);
    printf("Bidders:\n");
    for (int i = 0; i < auction->numberOfBidders; i++) {
        printf("  %s: $%.2f\n", auction->bidders[i].name, auction->bidders[i].bidAmount);
    }
    printf("\n");
}

void registerBidder(Auction *auction) {
    if (auction->numberOfBidders >= MAX_BIDDERS) {
        printf("Bidder limit reached. Cannot register more bidders.\n");
        return;
    }
    Bidder newBidder;
    printf("Enter your name: ");
    fgets(newBidder.name, MAX_NAME_LENGTH, stdin);
    newBidder.name[strcspn(newBidder.name, "\n")] = 0;  // Remove newline

    newBidder.bidAmount = auction->startingPrice; // Start with the starting price
    auction->bidders[auction->numberOfBidders++] = newBidder;
    printf("%s has registered to bid!\n", newBidder.name);
}

void placeBid(Auction *auction) {
    char name[MAX_NAME_LENGTH];
    float bidAmount;

    printf("Enter your name to place a bid: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;  // Remove newline

    for (int i = 0; i < auction->numberOfBidders; i++) {
        if (strcmp(auction->bidders[i].name, name) == 0) {
            printf("Enter your bid amount: $");
            scanf("%f", &bidAmount);
            getchar(); // Consume newline after float input

            if (bidAmount <= auction->bidders[i].bidAmount) {
                printf("Bid must be higher than your previous bid of $%.2f\n", auction->bidders[i].bidAmount);
                return;
            }

            auction->bidders[i].bidAmount = bidAmount;
            printf("Bid of $%.2f placed by %s!\n", bidAmount, name);
            return;
        }
    }

    printf("Bidder not found. Please register first.\n");
}

void endAuction(Auction *auction) {
    auction->auctionActive = 0;
    printf("The auction for %s has ended.\n", auction->item);
    float highestBid = -1;
    char winner[MAX_NAME_LENGTH];

    for (int i = 0; i < auction->numberOfBidders; i++) {
        if (auction->bidders[i].bidAmount > highestBid) {
            highestBid = auction->bidders[i].bidAmount;
            strcpy(winner, auction->bidders[i].name);
        }
    }
    
    printf("The winner is %s with a bid of $%.2f!\n", winner, highestBid);
}

int main() {
    Auction auction;
    initializeAuction(&auction, "Enchanted Tapestry of Lost Dreams", 50.0);
    
    while (auction.auctionActive) {
        displayAuctionStatus(&auction);
        printf("Choices:\n1. Register Bidder\n2. Place Bid\n3. End Auction\nChoose an option: ");
        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        switch (choice) {
            case 1:
                registerBidder(&auction);
                break;
            case 2:
                placeBid(&auction);
                break;
            case 3:
                endAuction(&auction);
                break;
            default:
                printf("Unusual choice. Try again!\n");
                break;
        }
        sleep(1); // Pause for surreal effect
    }

    return 0;
}