//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100

typedef struct {
    char name[50];
    int id;
    int highest_bid;
} Bidder;

typedef struct {
    char name[50];
    int id;
    int price;
    int bidder_id;
} Item;

void init_bidders(Bidder* bidders) {
    int i;
    for(i=0; i<MAX_BIDDERS; i++) {
        bidders[i].id = i;
        bidders[i].highest_bid = 0;
    }
}

void init_items(Item* items) {
    int i;
    for(i=0; i<MAX_ITEMS; i++) {
        items[i].id = i;
        items[i].price = rand()%1000;
        items[i].bidder_id = -1;
    }
}

void display_items(Item* items) {
    int i;
    for(i=0; i<MAX_ITEMS; i++) {
        if(items[i].bidder_id!= -1) {
            printf("Item %d - %s - Bidder: %d - Price: $%d\n", i+1, items[i].name, items[i].bidder_id+1, items[i].price);
        } else {
            printf("Item %d - %s - No bids yet\n", i+1, items[i].name);
        }
    }
}

void place_bid(Bidder* bidders, Item* items, int item_id, int bidder_id, int bid_amount) {
    if(bid_amount > items[item_id].price) {
        items[item_id].price = bid_amount;
        items[item_id].bidder_id = bidder_id;
    } else {
        printf("Bid amount is too low.\n");
    }
}

int main() {
    Bidder bidders[MAX_BIDDERS];
    Item items[MAX_ITEMS];

    init_bidders(bidders);
    init_items(items);

    int i;
    for(i=0; i<MAX_BIDDERS; i++) {
        printf("Enter name for bidder %d: ", i+1);
        scanf("%s", bidders[i].name);
    }

    int choice;
    do {
        system("clear");
        printf("Digital Auction System\n");
        printf("1. Place a bid\n");
        printf("2. Display items\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                int item_id, bidder_id, bid_amount;
                printf("Enter item ID: ");
                scanf("%d", &item_id);
                printf("Enter bidder ID: ");
                scanf("%d", &bidder_id);
                printf("Enter bid amount: $");
                scanf("%d", &bid_amount);

                place_bid(bidders, items, item_id-1, bidder_id-1, bid_amount);
                break;

            case 2:
                display_items(items);
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= 3);

    return 0;
}