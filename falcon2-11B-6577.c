//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int itemId;
    int price;
    int bidCount;
} Item;

typedef struct {
    Item items[100];
    int currentBidder;
    int currentBid;
    int numItems;
} Auction;

void initializeAuction(Auction* auction) {
    for (int i = 0; i < 100; i++) {
        auction->items[i].itemId = i + 1;
        auction->items[i].price = rand() % 100 + 1;
        auction->items[i].bidCount = 0;
    }
    auction->currentBidder = 0;
    auction->currentBid = 0;
    auction->numItems = 100;
}

void printAuction(Auction* auction) {
    printf("Item ID | Price | Bid Count\n");
    for (int i = 0; i < auction->numItems; i++) {
        printf("%2d | %2d | %2d\n", auction->items[i].itemId, auction->items[i].price, auction->items[i].bidCount);
    }
}

void bid(Auction* auction, int itemId) {
    for (int i = 0; i < auction->numItems; i++) {
        if (auction->items[i].itemId == itemId) {
            if (auction->items[i].bidCount > 0) {
                printf("Error: You cannot bid on an item that has already been bid on.\n");
                return;
            }
            auction->items[i].price += 1;
            auction->items[i].bidCount++;
            printf("You have successfully bid on item %d for %d\n", itemId, auction->items[i].price);
            return;
        }
    }
    printf("Error: Item %d does not exist in the auction.\n", itemId);
}

void nextBid(Auction* auction) {
    if (auction->currentBidder >= auction->numItems) {
        printf("End of auction.\n");
        return;
    }
    auction->currentBidder++;
    if (auction->currentBid == 0) {
        printf("The current bid is 0.\n");
    } else {
        printf("The current bid is %d.\n", auction->currentBid);
    }
}

int main() {
    srand(time(NULL));
    Auction auction;
    initializeAuction(&auction);
    printAuction(&auction);
    printf("Press Enter to start bidding: ");
    getchar();
    int itemId = 0;
    while (1) {
        printf("Enter an item ID to bid on (0 to end bidding): ");
        scanf("%d", &itemId);
        if (itemId == 0) {
            break;
        }
        bid(&auction, itemId);
        nextBid(&auction);
    }
    printAuction(&auction);
    return 0;
}