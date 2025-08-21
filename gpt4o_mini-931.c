//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BIDS 10
#define MAX_NAME 50
#define MAX_ITEMS 5

typedef struct {
    char itemName[MAX_NAME];
    int basePrice;
    char highestBidder[MAX_NAME];
    int highestBid;
    int bidsCount;
} Item;

Item items[MAX_ITEMS];

// Function to initialize auction items
void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        snprintf(items[i].itemName, sizeof(items[i].itemName), "Item_%d", i + 1);
        items[i].basePrice = 100 + (i * 50);
        items[i].highestBid = 0;
        items[i].bidsCount = 0;
        strcpy(items[i].highestBidder, "No bids yet");
    }
}

// Function to display auction items
void displayItems() {
    printf("\nAuction Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s | Base Price: $%d | Highest Bid: $%d | Highest Bidder: %s\n",
               i + 1, items[i].itemName, items[i].basePrice, items[i].highestBid, items[i].highestBidder);
    }
}

// Function to place a bid
void* placeBid(void* arg) {
    int itemIndex = *((int*)arg);
    char bidderName[MAX_NAME];
    int bidAmount;

    printf("\nEnter your name for bidding: ");
    scanf("%s", bidderName);
    
    printf("Entering bids for %s. Minimum bid is $%d.\n", items[itemIndex].itemName, items[itemIndex].highestBid + 1);
    
    while (1) {
        printf("Enter your bid amount: ");
        scanf("%d", &bidAmount);

        if (bidAmount <= items[itemIndex].highestBid) {
            printf("Bid must be higher than the current highest bid of $%d!\n", items[itemIndex].highestBid);
        } else {
            items[itemIndex].highestBid = bidAmount;
            strcpy(items[itemIndex].highestBidder, bidderName);
            items[itemIndex].bidsCount++;
            printf("Bid of $%d placed by %s on %s!\n", bidAmount, bidderName, items[itemIndex].itemName);
            break;
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_BIDS];
    int itemIndex[MAX_BIDS];
    int choice;

    initializeItems();

    while (1) {
        displayItems();
        printf("\nChoose an item to bid on (1 to %d) or 0 to exit: ", MAX_ITEMS);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > MAX_ITEMS) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        itemIndex[choice - 1] = choice - 1;

        pthread_create(&threads[choice - 1], NULL, placeBid, &itemIndex[choice - 1]);
        pthread_join(threads[choice - 1], NULL);
    }

    printf("\nAuction ended! Summary of bids:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s | Highest Bid: $%d | Highest Bidder: %s\n", items[i].itemName, items[i].highestBid, items[i].highestBidder);
    }

    return 0;
}