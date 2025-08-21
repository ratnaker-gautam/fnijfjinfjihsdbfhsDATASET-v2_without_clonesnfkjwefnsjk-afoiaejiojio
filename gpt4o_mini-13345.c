//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEM_NAME 50
#define MAX_BIDDER_NAME 50
#define MAX_BIDS 100

typedef struct {
    char itemName[MAX_ITEM_NAME];
    float startingBid;
    float highestBid;
    char highestBidder[MAX_BIDDER_NAME];
    int bidCount;
} AuctionItem;

AuctionItem auctionItems[MAX_BIDS];
int itemCounter = 0;

void addAuctionItem(char *name, float price) {
    strcpy(auctionItems[itemCounter].itemName, name);
    auctionItems[itemCounter].startingBid = price;
    auctionItems[itemCounter].highestBid = price;
    strcpy(auctionItems[itemCounter].highestBidder, "None");
    auctionItems[itemCounter].bidCount = 0;
    itemCounter++;
}

void placeBid(int itemIndex, char *bidderName, float bidAmount) {
    if (itemIndex < 0 || itemIndex >= itemCounter) {
        printf("The rabbit hole doesn't offer that item.\n");
        return;
    }
    if (bidAmount > auctionItems[itemIndex].highestBid) {
        auctionItems[itemIndex].highestBid = bidAmount;
        strcpy(auctionItems[itemIndex].highestBidder, bidderName);
        auctionItems[itemIndex].bidCount++;
        printf("A bid has been placed by %s for %.2f on '%s'.\n",
                bidderName, bidAmount, auctionItems[itemIndex].itemName);
    } else {
        printf("The echoes of the dusk remind you that your bid must be higher.\n");
    }
}

void listAuctionItems() {
    printf("The market of dreams opens! Items available for bid:\n");
    for (int i = 0; i < itemCounter; i++) {
        printf("Item %d: '%s' - Starting Bid: %.2f, Current Bid: %.2f by %s\n",
               i + 1, auctionItems[i].itemName,
               auctionItems[i].startingBid,
               auctionItems[i].highestBid,
               auctionItems[i].highestBidder);
    }
}

void surrealWelcome() {
    printf("Welcome to the Digital Auction, where clocks melt and dreams fly!\n");
    printf("Here, the items are not always what they seem...\n");
}

int main() {
    surrealWelcome();
    
    addAuctionItem("Golden Egg of Perception", 1000.00);
    addAuctionItem("Crown of Forgotten Whispers", 2500.00);
    addAuctionItem("Canvas of Eternal Twilight", 5000.00);
    
    listAuctionItems();
    
    char bidderName[MAX_BIDDER_NAME];
    float bidAmount;
    int itemNumber;

    while (1) {
        printf("Enter your name, traveler: ");
        scanf("%s", bidderName);
        
        printf("Select an item number to bid or type 0 to exit: ");
        scanf("%d", &itemNumber);
        if (itemNumber == 0) {
            printf("You have chosen the path of retreat into the fog of forgotten dreams.\n");
            break;
        }
        
        printf("Enter your bid amount: ");
        scanf("%f", &bidAmount);

        placeBid(itemNumber - 1, bidderName, bidAmount);
        
        printf("\n");
        listAuctionItems();
    }
    
    printf("As the stars whisper among themselves, you leave the auction with memories\n");
    printf("of bids placed, dreams chased, and the surreal journey unveiled.\n");
    
    return 0;
}