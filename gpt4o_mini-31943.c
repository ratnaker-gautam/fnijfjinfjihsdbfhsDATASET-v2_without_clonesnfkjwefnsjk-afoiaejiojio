//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDS 100
#define MAX_USERS 50
#define MAX_AUCTIONS 10
#define NAME_LENGTH 30

typedef struct {
    char bidderName[NAME_LENGTH];
    double bidAmount;
} Bid;

typedef struct {
    int auctionID;
    char itemName[NAME_LENGTH];
    double startingPrice;
    double reservePrice;
    Bid bids[MAX_BIDS];
    int numberOfBids;
} Auction;

typedef struct {
    char userName[NAME_LENGTH];
    Auction auctions[MAX_AUCTIONS];
    int numberOfAuctions;
} User;

User users[MAX_USERS];
int numberOfUsers = 0;

void createAuction(int userIndex);
void placeBid(int userIndex);
void displayWinningBid(Auction *auction);

int main() {
    int choice, userIndex;

    while (1) {
        printf("\nDigital Auction System\n");
        printf("1. Create User\n");
        printf("2. Create Auction\n");
        printf("3. Place Bid\n");
        printf("4. Display Winning Bid\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (numberOfUsers < MAX_USERS) {
                    printf("Enter username: ");
                    scanf("%s", users[numberOfUsers].userName);
                    users[numberOfUsers].numberOfAuctions = 0;
                    numberOfUsers++;
                    printf("User created successfully.\n");
                } else {
                    printf("Maximum user limit reached.\n");
                }
                break;

            case 2:
                printf("Select User (0 to %d): ", numberOfUsers - 1);
                scanf("%d", &userIndex);
                if (userIndex >= 0 && userIndex < numberOfUsers) {
                    createAuction(userIndex);
                } else {
                    printf("Invalid user index.\n");
                }
                break;

            case 3:
                printf("Select User (0 to %d): ", numberOfUsers - 1);
                scanf("%d", &userIndex);
                if (userIndex >= 0 && userIndex < numberOfUsers) {
                    placeBid(userIndex);
                } else {
                    printf("Invalid user index.\n");
                }
                break;

            case 4:
                printf("Select User (0 to %d): ", numberOfUsers - 1);
                scanf("%d", &userIndex);
                if (userIndex >= 0 && userIndex < numberOfUsers) {
                    for (int i = 0; i < users[userIndex].numberOfAuctions; i++) {
                        displayWinningBid(&users[userIndex].auctions[i]);
                    }
                } else {
                    printf("Invalid user index.\n");
                }
                break;

            case 5:
                printf("Exiting the auction system.\n");
                exit(0);

            default:
                printf("Invalid choice. Please select again.\n");
        }
    }

    return 0;
}

void createAuction(int userIndex) {
    if (users[userIndex].numberOfAuctions < MAX_AUCTIONS) {
        Auction *auction = &users[userIndex].auctions[users[userIndex].numberOfAuctions];
        auction->auctionID = users[userIndex].numberOfAuctions + 1; // Simple auction ID
        printf("Enter item name: ");
        scanf("%s", auction->itemName);
        printf("Enter starting price: ");
        scanf("%lf", &auction->startingPrice);
        printf("Enter reserve price: ");
        scanf("%lf", &auction->reservePrice);
        auction->numberOfBids = 0;
        users[userIndex].numberOfAuctions++;
        printf("Auction created successfully with ID %d.\n", auction->auctionID);
    } else {
        printf("Maximum auction limit reached for user.\n");
    }
}

void placeBid(int userIndex) {
    int auctionID;
    double bidAmount;
    printf("Enter auction ID to place a bid: ");
    scanf("%d", &auctionID);
    
    for (int i = 0; i < users[userIndex].numberOfAuctions; i++) {
        if (users[userIndex].auctions[i].auctionID == auctionID) {
            Auction *auction = &users[userIndex].auctions[i];
            if (auction->numberOfBids < MAX_BIDS) {
                printf("Enter bid amount: ");
                scanf("%lf", &bidAmount);
                if (bidAmount > auction->startingPrice) {
                    printf("Enter your name: ");
                    scanf("%s", auction->bids[auction->numberOfBids].bidderName);
                    auction->bids[auction->numberOfBids].bidAmount = bidAmount;
                    auction->numberOfBids++;
                    printf("Bid placed successfully.\n");
                } else {
                    printf("Bid must be greater than starting price.\n");
                }
            } else {
                printf("Maximum bid limit reached for this auction.\n");
            }
            return;
        }
    }
    printf("Auction not found.\n");
}

void displayWinningBid(Auction *auction) {
    if (auction->numberOfBids == 0) {
        printf("No bids placed for auction %d: %s\n", auction->auctionID, auction->itemName);
        return;
    }
    
    Bid winningBid = auction->bids[0];
    for (int i = 1; i < auction->numberOfBids; i++) {
        if (auction->bids[i].bidAmount > winningBid.bidAmount) {
            winningBid = auction->bids[i];
        }
    }

    printf("Winning bid for auction %d: %s bid %.2f\n", auction->auctionID, winningBid.bidderName, winningBid.bidAmount);
}