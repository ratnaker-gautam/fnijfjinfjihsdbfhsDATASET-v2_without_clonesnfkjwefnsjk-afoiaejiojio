//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_ITEMS 50
#define MAX_BID_HISTORY 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float highestBid;
    char highestBidder[MAX_NAME_LENGTH];
    char bidHistory[MAX_BID_HISTORY][MAX_NAME_LENGTH];
    float bidAmount[MAX_BID_HISTORY];
    int bidCount;
} Item;

typedef struct {
    char username[MAX_NAME_LENGTH];
    float balance;
} User;

void paranoiaCheck(User* user, Item* item, float bid) {
    if (bid <= item->highestBid) {
        printf("Paranoia Alert: The bid %.2f is not high enough!\n", bid);
        exit(EXIT_FAILURE);
    } 
    if (bid > user->balance) {
        printf("Paranoia Alert: User %s cannot afford this bid of %.2f!\n", user->username, bid);
        exit(EXIT_FAILURE);
    } 
    printf("All systems nominal — proceeding with bid!\n");
}

void placeBid(User* user, Item* item) {
    float bid;
    printf("User %s, place your bid for %s: ", user->username, item->name);
    scanf("%f", &bid);
    
    paranoiaCheck(user, item, bid);

    // Update item details
    item->highestBid = bid;
    strcpy(item->highestBidder, user->username);
    
    // Update bid history
    if (item->bidCount < MAX_BID_HISTORY) {
        strcpy(item->bidHistory[item->bidCount], user->username);
        item->bidAmount[item->bidCount] = bid;
        item->bidCount++;
    }

    // Deduct balance
    user->balance -= bid;

    printf("Bid placed successfully! Current highest bid for %s is %.2f by %s.\n", item->name, item->highestBid, item->highestBidder);
}

void displayItems(Item* items, int itemCount) {
    printf("\nAvailable Auction Items:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d: %s, Current Highest Bid: %.2f, Highest Bidder: %s\n", 
               i+1, items[i].name, items[i].highestBid, items[i].highestBidder);
    }
}

void initializeItems(Item* items, int* itemCount) {
    // make sure to initialize items with paranoia
    strcpy(items[0].name, "Antique vase");
    items[0].highestBid = 0;
    strcpy(items[0].highestBidder, "None");
    items[0].bidCount = 0;

    strcpy(items[1].name, "Vintage car");
    items[1].highestBid = 0;
    strcpy(items[1].highestBidder, "None");
    items[1].bidCount = 0;

    *itemCount = 2; // two items initialized
}

int main() {
    User users[MAX_USERS];
    Item items[MAX_ITEMS];
    int userCount = 0, itemCount = 0;

    // Initializing users for paranoia:
    strcpy(users[userCount].username, "JohnDoe");
    users[userCount].balance = 500.0; userCount++;
    
    strcpy(users[userCount].username, "JaneDoe");
    users[userCount].balance = 300.0; userCount++;

    // initialize items
    initializeItems(items, &itemCount);

    // Begin auction
    int choice;
    while (1) {
        displayItems(items, itemCount);
        
        printf("Enter your user index to bid (1 for JohnDoe, 2 for JaneDoe): ");
        scanf("%d", &choice);
        if (choice < 1 || choice > userCount) {
            printf("Paranoia Alert: Invalid user selection!\n");
            continue;
        }

        placeBid(&users[choice - 1], &items[0]); // placing bid for the first item for simplicity
    }

    return 0;
}