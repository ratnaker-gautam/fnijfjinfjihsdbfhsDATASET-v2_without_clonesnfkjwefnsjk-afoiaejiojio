//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define MAX_ITEM_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float currentBid;
} User;

typedef struct {
    char itemName[MAX_ITEM_LENGTH];
    User highestBidder;
} AuctionItem;

void registerUser(User* users, int* userCount) {
    if (*userCount >= MAX_USERS) {
        printf("User limit reached. Cannot register more users.\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", users[*userCount].name);
    users[*userCount].currentBid = 0.0;
    (*userCount)++;
    printf("User %s registered successfully!\n", users[*userCount - 1].name);
}

void placeBid(User* users, int userCount, AuctionItem* item) {
    char userName[MAX_NAME_LENGTH];
    float bidAmount;

    printf("Enter your name to place a bid: ");
    scanf("%s", userName);

    int userIndex = -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].name, userName) == 0) {
            userIndex = i;
            break;
        }
    }

    if (userIndex == -1) {
        printf("User not found. Please register first.\n");
        return;
    }
    
    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);
    
    if (bidAmount > item->highestBidder.currentBid) {
        item->highestBidder = users[userIndex];
        item->highestBidder.currentBid = bidAmount;
        printf("Bid placed successfully! Current highest bid is now %.2f by %s.\n", item->highestBidder.currentBid, item->highestBidder.name);
    } else {
        printf("Your bid must be higher than the current highest bid (%.2f).\n", item->highestBidder.currentBid);
    }
}

void displayCurrentBid(AuctionItem* item) {
    if (item->highestBidder.currentBid > 0) {
        printf("Current highest bid for %s is %.2f by %s.\n", item->itemName, item->highestBidder.currentBid, item->highestBidder.name);
    } else {
        printf("No bids placed for %s yet.\n", item->itemName);
    }
}

int main() {
    User users[MAX_USERS];
    int userCount = 0;

    AuctionItem auctionItem;
    strcpy(auctionItem.itemName, "Antique Vase");
    auctionItem.highestBidder.currentBid = 0.0;

    int choice;

    do {
        printf("\nDigital Auction System\n");
        printf("1. Register User\n");
        printf("2. Place Bid\n");
        printf("3. Display Current Bid\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser(users, &userCount);
                break;
            case 2:
                placeBid(users, userCount, &auctionItem);
                break;
            case 3:
                displayCurrentBid(&auctionItem);
                break;
            case 4:
                printf("Exiting the auction system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}