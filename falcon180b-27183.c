//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 50
#define MAX_BIDS 1000

typedef struct {
    char name[50];
    int highest_bid;
} Bidder;

typedef struct {
    char name[50];
    int starting_price;
    int current_price;
    Bidder highest_bidder;
} Item;

void initialize_bidders(Bidder bidders[]) {
    for (int i = 0; i < MAX_BIDDERS; i++) {
        bidders[i].highest_bid = 0;
    }
}

void initialize_items(Item items[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].starting_price = 0;
        items[i].current_price = 0;
        items[i].highest_bidder.highest_bid = 0;
    }
}

int main() {
    Bidder bidders[MAX_BIDDERS];
    initialize_bidders(bidders);

    Item items[MAX_ITEMS];
    initialize_items(items);

    int num_items;
    printf("Enter the number of items: ");
    scanf("%d", &num_items);

    for (int i = 0; i < num_items; i++) {
        printf("Enter the name of item %d: ", i+1);
        scanf("%s", items[i].name);
        printf("Enter the starting price of item %d: ", i+1);
        scanf("%d", &items[i].starting_price);
    }

    int num_bidders;
    printf("Enter the number of bidders: ");
    scanf("%d", &num_bidders);

    for (int i = 0; i < num_bidders; i++) {
        printf("Enter the name of bidder %d: ", i+1);
        scanf("%s", bidders[i].name);
    }

    int choice;
    do {
        printf("\nDigital Auction System\n");
        printf("1. Place a bid\n");
        printf("2. View current bids\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the item number: ");
                scanf("%d", &items[0].current_price);
                break;
            case 2:
                printf("\nCurrent bids:\n");
                for (int i = 0; i < MAX_ITEMS; i++) {
                    printf("Item %d: %d\n", i+1, items[i].current_price);
                }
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