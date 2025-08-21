//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10
#define MAX_BIDDERS 20
#define MAX_BIDS 30

typedef struct {
    char name[50];
    int bid;
} Bidder;

typedef struct {
    char name[50];
    int price;
    Bidder highestBidder;
} Item;

void initItem(Item* item) {
    strcpy(item->name, "Surrealist Painting");
    item->price = 100;
    strcpy(item->highestBidder.name, "");
    item->highestBidder.bid = 0;
}

void initBidders(Bidder* bidders) {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        strcpy(bidders[i].name, "");
        bidders[i].bid = 0;
    }
}

void displayItem(Item* item) {
    printf("Item: %s\n", item->name);
    printf("Current bid: $%d by %s\n", item->highestBidder.bid, item->highestBidder.name);
}

void placeBid(Item* item, Bidder* bidder) {
    if (item->highestBidder.bid <= bidder->bid) {
        item->highestBidder = *bidder;
        item->highestBidder.bid = bidder->bid;
    }
}

int main() {
    Item item;
    initItem(&item);

    Bidder bidders[MAX_BIDDERS];
    initBidders(bidders);

    int choice;
    do {
        printf("Digital Auction System\n");
        printf("1. Place a bid\n");
        printf("2. View current bids\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int bid;
                printf("Enter your bid:\n");
                scanf("%d", &bid);

                char name[50];
                printf("Enter your name:\n");
                scanf("%s", name);

                for (int i = 0; i < MAX_BIDDERS; i++) {
                    if (strcmp(name, bidders[i].name) == 0) {
                        placeBid(&item, &bidders[i]);
                        break;
                    }
                }
                break;
            case 2:
                displayItem(&item);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}