//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDS 100
#define MAX_AUCTIONS 10
#define ITEM_NAME_SIZE 50
#define USER_NAME_SIZE 50

typedef struct {
    char username[USER_NAME_SIZE];
    float bidAmount;
} Bid;

typedef struct {
    char itemName[ITEM_NAME_SIZE];
    char auctionEndTime[20];
    Bid bids[MAX_BIDS];
    int bidCount;
} Auction;

void createAuction(Auction *auction);
void placeBid(Auction *auction);
void displayAuction(const Auction *auction);
void declareWinner(const Auction *auction);

int main() {
    Auction auctions[MAX_AUCTIONS];
    int auctionCount = 0;
    int choice;

    while(1) {
        printf("\n--- Digital Auction System ---\n");
        printf("1. Create Auction\n");
        printf("2. Place Bid\n");
        printf("3. Display Auction\n");
        printf("4. Declare Winner\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // to consume the newline character left by scanf

        switch(choice) {
            case 1:
                if(auctionCount < MAX_AUCTIONS) {
                    createAuction(&auctions[auctionCount]);
                    auctionCount++;
                } else {
                    printf("Maximum auctions created.\n");
                }
                break;
            case 2:
                for(int i = 0; i < auctionCount; i++) {
                    printf("%d. %s\n", i + 1, auctions[i].itemName);
                }
                printf("Select auction number to place a bid: ");
                int auctionNumber;
                scanf("%d", &auctionNumber);
                if(auctionNumber > 0 && auctionNumber <= auctionCount) {
                    placeBid(&auctions[auctionNumber - 1]);
                } else {
                    printf("Invalid auction number.\n");
                }
                break;
            case 3:
                for(int i = 0; i < auctionCount; i++) {
                    printf("\nAuction %d:\n", i + 1);
                    displayAuction(&auctions[i]);
                }
                break;
            case 4:
                for(int i = 0; i < auctionCount; i++) {
                    printf("\nAuction %d:\n", i + 1);
                    declareWinner(&auctions[i]);
                }
                break;
            case 5:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}

void createAuction(Auction *auction) {
    printf("Enter the item name: ");
    fgets(auction->itemName, ITEM_NAME_SIZE, stdin);
    auction->itemName[strcspn(auction->itemName, "\n")] = 0; // remove newline

    // Set auction end time to 1 minute from now
    time_t now = time(NULL);
    struct tm *endTime = localtime(&now);
    endTime->tm_min += 1; // add one minute
    strftime(auction->auctionEndTime, sizeof(auction->auctionEndTime), "%Y-%m-%d %H:%M:%S", endTime);

    auction->bidCount = 0;
    printf("Auction created for '%s', ends at: %s\n", auction->itemName, auction->auctionEndTime);
}

void placeBid(Auction *auction) {
    if(auction->bidCount >= MAX_BIDS) {
        printf("No more bids can be placed for this auction.\n");
        return;
    }

    Bid *newBid = &auction->bids[auction->bidCount];

    printf("Enter your username: ");
    fgets(newBid->username, USER_NAME_SIZE, stdin);
    newBid->username[strcspn(newBid->username, "\n")] = 0; // remove newline

    printf("Enter your bid amount: ");
    scanf("%f", &newBid->bidAmount);
    getchar();  // to consume the newline character left by scanf

    auction->bidCount++;
    printf("Bid placed successfully by %s for amount %.2f\n", newBid->username, newBid->bidAmount);
}

void displayAuction(const Auction *auction) {
    printf("Item Name: %s\n", auction->itemName);
    printf("Auction Ends At: %s\n", auction->auctionEndTime);
    printf("Number of Bids: %d\n", auction->bidCount);
    for(int i = 0; i < auction->bidCount; i++) {
        printf("Bid %d: %s - %.2f\n", i + 1, auction->bids[i].username, auction->bids[i].bidAmount);
    }
}

void declareWinner(const Auction *auction) {
    if(auction->bidCount == 0) {
        printf("No bids placed for the auction of '%s'\n", auction->itemName);
        return;
    }

    Bid highestBid = auction->bids[0];
    for(int i = 1; i < auction->bidCount; i++) {
        if(auction->bids[i].bidAmount > highestBid.bidAmount) {
            highestBid = auction->bids[i];
        }
    }

    printf("The winner of the auction for '%s' is %s with a bid of %.2f\n", auction->itemName, highestBid.username, highestBid.bidAmount);
}