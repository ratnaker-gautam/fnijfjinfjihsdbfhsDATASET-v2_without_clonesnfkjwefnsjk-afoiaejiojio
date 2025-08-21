//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for auction items
typedef struct {
    char itemName[50];
    int currentBid;
    char highestBidder[50];
} AuctionItem;

// Function prototypes
void displayAuctionItem(AuctionItem item);
void placeBid(AuctionItem *item);

int main() {
    AuctionItem item;
    
    // Initializing the auction item
    strcpy(item.itemName, "Invisible Unicorn");
    item.currentBid = 100;
    strcpy(item.highestBidder, "No one, because it's invisible!");

    printf("Welcome to the Most Serious Auction Ever!\n");
    printf("Today, we have an exciting item up for grabs: %s\n", item.itemName);
    printf("Starting bid: $%d. Be careful, it may kick you!\n\n", item.currentBid);

    // Start auction loop
    while (1) {
        displayAuctionItem(item);
        placeBid(&item);
        
        // Check if the user wants to continue
        char cont;
        printf("Do you want to bid again? (y/n): ");
        scanf(" %c", &cont);
        if (cont != 'y') {
            printf("Thanks for participating! Remember to feed your invisible unicorn!\n");
            break;
        }
    }

    printf("Goodbye! Don't forget your unicorn's leash!\n");
    return 0;
}

// Function to display current auction item
void displayAuctionItem(AuctionItem item) {
    printf("Current highest bid for %s: $%d by %s\n", item.itemName, item.currentBid, item.highestBidder);
    printf("What a bargain! You'd be crazy not to bid!\n\n");
}

// Function to place a bid
void placeBid(AuctionItem *item) {
    char bidder[50];
    int bidAmount;
    
    printf("Enter your name (or a name you'd like to steal): ");
    scanf("%s", bidder);
    printf("Enter your bid amount (or your best guess): ");
    scanf("%d", &bidAmount);

    // Basic input validation
    if (bidAmount <= item->currentBid) {
        printf("Nice try, %s! But your bid is about as useful as a screen door on a submarine!\n\n", bidder);
        return;
    }

    // Update highest bid
    item->currentBid = bidAmount;
    strcpy(item->highestBidder, bidder);

    printf("Congratulations, %s! You've bid $%d for %s.\n", bidder, bidAmount, item->itemName);
    printf("Just remember: with great power comes great responsibility (and possibly a unicorn license)!\n\n");
}

/*
This auction system is just for fun! If you actually bid,
please make sure not to bring your own invisible unicorns.

PRO TIP: Always check under your couch for change before bidding!
*/