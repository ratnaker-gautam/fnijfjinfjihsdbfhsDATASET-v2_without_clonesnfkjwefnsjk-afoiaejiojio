//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 10
#define MAX_AUCTIONS 5
#define USERNAME_LENGTH 30
#define ITEM_NAME_LENGTH 50

typedef struct {
    char itemName[ITEM_NAME_LENGTH];
    float currentBid;
    char highestBidder[USERNAME_LENGTH];
    int auctionActive;
} Auction;

typedef struct {
    char username[USERNAME_LENGTH];
    int userActive;
} User;

User users[MAX_USERS];
Auction auctions[MAX_AUCTIONS];

void initializeUsers() {
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].userActive = 0;
    }
}

void initializeAuctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        auctions[i].auctionActive = 0;
        auctions[i].currentBid = 0.0;
    }
}

void createAuction() {
    int auctionIndex;
    char itemName[ITEM_NAME_LENGTH];

    printf("Enter auction item name: ");
    scanf(" %[^\n]", itemName);

    for (auctionIndex = 0; auctionIndex < MAX_AUCTIONS; auctionIndex++) {
        if (auctions[auctionIndex].auctionActive == 0) {
            strcpy(auctions[auctionIndex].itemName, itemName);
            auctions[auctionIndex].auctionActive = 1;
            auctions[auctionIndex].currentBid = 0.0;
            printf("Auction for '%s' created successfully!\n", itemName);
            return;
        }
    }
    printf("No available auction slots.\n");
}

void placeBid(int userIndex) {
    int auctionIndex;
    float bidAmount;
    
    printf("Enter the auction index to bid on: ");
    scanf("%d", &auctionIndex);
    
    if (auctionIndex < 0 || auctionIndex >= MAX_AUCTIONS || !auctions[auctionIndex].auctionActive) {
        printf("Invalid auction index!\n");
        return;
    }

    printf("Current highest bid on '%s' is %.2f by '%s'.\n", 
           auctions[auctionIndex].itemName, 
           auctions[auctionIndex].currentBid, 
           auctions[auctionIndex].highestBidder);

    printf("Enter your bid amount: ");
    scanf("%f", &bidAmount);

    if (bidAmount > auctions[auctionIndex].currentBid) {
        auctions[auctionIndex].currentBid = bidAmount;
        strcpy(auctions[auctionIndex].highestBidder, users[userIndex].username);
        printf("Bid recorded! You are now the highest bidder for '%s'.\n", auctions[auctionIndex].itemName);
    } else {
        printf("Your bid must be higher than the current bid of %.2f.\n", auctions[auctionIndex].currentBid);
    }
}

void viewAuctions() {
    for (int i = 0; i < MAX_AUCTIONS; i++) {
        if (auctions[i].auctionActive) {
            printf("Auction #%d: Item: '%s', Current Bid: %.2f, Highest Bidder: '%s'\n", 
                  i, 
                  auctions[i].itemName, 
                  auctions[i].currentBid, 
                  auctions[i].highestBidder[0] ? auctions[i].highestBidder : "None");
        }
    }
}

void registerUser() {
    char username[USERNAME_LENGTH];
    for (int i = 0; i < MAX_USERS; i++) {
        if (!users[i].userActive) {
            printf("Enter your username: ");
            scanf(" %[^\n]", username);
            strcpy(users[i].username, username);
            users[i].userActive = 1;
            printf("User '%s' registered successfully!\n", username);
            return;
        }
    }
    printf("User limit reached.\n");
}

void auctionMenu(int userIndex) {
    int choice;
    do {
        printf("\n--- Auction Menu ---\n");
        printf("1. Create Auction\n");
        printf("2. Place Bid\n");
        printf("3. View Auctions\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAuction(); break;
            case 2: placeBid(userIndex); break;
            case 3: viewAuctions(); break;
            case 4: printf("Exiting auction menu...\n"); break;
            default: printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 4);
}

int main() {
    int userChoice;
    initializeUsers();
    initializeAuctions();

    do {
        printf("\n--- Digital Auction System ---\n");
        printf("1. Register User\n");
        printf("2. Exit\n");
        printf("Select an option: ");
        scanf("%d", &userChoice);

        if (userChoice == 1) {
            registerUser();
            printf("User registered. Proceeding to auction menu...\n");
            auctionMenu(userChoice);  // Pass the userIndex
        }
    } while (userChoice != 2);

    printf("Thank you for using the Digital Auction System!\n");
    return 0;
}