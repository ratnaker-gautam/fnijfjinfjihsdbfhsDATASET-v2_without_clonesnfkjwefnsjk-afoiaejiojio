//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
    char name[50];
    char password[20];
    int userID;
} User;

typedef struct {
    char itemName[50];
    int itemID;
    int startingPrice;
    int currentPrice;
    int highestBidderID;
    time_t auctionEndTime;
    int isActive;
} Item;

typedef struct {
    int itemID;
    int bidderID;
    int bidAmount;
} Bid;

User users[MAX_USERS];
Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int userCount = 0, itemCount = 0, bidCount = 0;

void initialize() {
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].userID = -1;
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].itemID = -1;
    }
    for (int i = 0; i < MAX_BIDS; i++) {
        bids[i].itemID = -1;
    }
}

int registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return -1;
    }
    User newUser;
    printf("Enter username: ");
    scanf("%s", newUser.name);
    printf("Enter password: ");
    scanf("%s", newUser.password);
    newUser.userID = userCount + 1; // Simple user ID assignment
    users[userCount++] = newUser;
    
    printf("User registered successfully! User ID: %d\n", newUser.userID);
    return newUser.userID;
}

void loginUser(int* loggedInUserID) {
    char username[50], password[20];
    
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].name, username) == 0 && strcmp(users[i].password, password) == 0) {
            *loggedInUserID = users[i].userID;
            printf("Login successful! User ID: %d\n", *loggedInUserID);
            return;
        }
    }
    
    printf("Invalid credentials.\n");
    *loggedInUserID = -1;
}

void createItem(int userID) {
    if (itemCount >= MAX_ITEMS) {
        printf("Item limit reached.\n");
        return;
    }
    
    Item newItem;
    printf("Enter item name: ");
    scanf("%s", newItem.itemName);
    printf("Enter starting price: ");
    scanf("%d", &newItem.startingPrice);
    newItem.currentPrice = newItem.startingPrice;
    newItem.highestBidderID = -1;
    newItem.isActive = 1;
    time(&newItem.auctionEndTime);
    newItem.auctionEndTime += 3600; // Auction lasts for 1 hour
    newItem.itemID = itemCount + 1;
    
    items[itemCount++] = newItem;
    printf("Item created successfully! Item ID: %d\n", newItem.itemID);
}

void bidItem(int userID) {
    int itemID, bidAmount;

    printf("Enter item ID to bid on: ");
    scanf("%d", &itemID);
    
    if (itemID < 1 || itemID > itemCount || !items[itemID - 1].isActive) {
        printf("Invalid or inactive item.\n");
        return;
    }

    Item currentItem = items[itemID - 1];
    time_t currentTime;
    time(&currentTime);

    if (currentTime > currentItem.auctionEndTime) {
        printf("Auction for this item has ended.\n");
        return;
    }

    printf("Enter your bid amount: ");
    scanf("%d", &bidAmount);

    if (bidAmount <= currentItem.currentPrice) {
        printf("Bid must be higher than current price (%d).\n", currentItem.currentPrice);
        return;
    }

    currentItem.currentPrice = bidAmount;
    currentItem.highestBidderID = userID;
    items[itemID - 1] = currentItem;  // Update the item in the array
    
    // Record the bid
    if (bidCount < MAX_BIDS) {
        Bid newBid = {itemID, userID, bidAmount};
        bids[bidCount++] = newBid;
        printf("Bid placed successfully!\n");
    } else {
        printf("Bid storage limit reached.\n");
    }
}

void closeAuction(int itemID) {
    Item *item = &items[itemID - 1];
    if (!item->isActive) {
        printf("Auction for this item is already closed.\n");
        return;
    }

    item->isActive = 0; // Mark auction as closed
    printf("Auction closed for item: %s. ", item->itemName);
    if (item->highestBidderID != -1) {
        printf("Highest bidder is User ID: %d with bid amount: %d\n", item->highestBidderID, item->currentPrice);
    } else {
        printf("No bids were placed.\n");
    }
}

void auctionMenu(int userID) {
    int choice, itemID;

    while (1) {
        printf("\n1. Create Item\n2. Bid on Item\n3. Close Auction\n4. Logout\nChoose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createItem(userID);
                break;
            case 2:
                bidItem(userID);
                break;
            case 3:
                printf("Enter item ID to close auction: ");
                scanf("%d", &itemID);
                closeAuction(itemID);
                break;
            case 4:
                printf("Logging out...\n");
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    int loggedInUserID;
    initialize();

    while (1) {
        printf("\n1. Register\n2. Login\n3. Exit\nChoose an option: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser(&loggedInUserID);
                if (loggedInUserID != -1) {
                    auctionMenu(loggedInUserID);
                }
                break;
            case 3:
                printf("Exiting the auction system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}