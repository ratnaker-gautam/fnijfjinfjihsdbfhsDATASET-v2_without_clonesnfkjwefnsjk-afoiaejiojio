//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int start_price;
    int current_price;
    int bidders_count;
    struct Bidder *bidders;
} Item;

typedef struct Bidder {
    char name[50];
    int bid_amount;
    struct Bidder *next;
} Bidder;

Item items[MAX_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].start_price = 0;
        items[i].current_price = 0;
        items[i].bidders_count = 0;
        items[i].bidders = NULL;
    }
}

void addItem(char *name, int start_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].start_price = start_price;
            items[i].current_price = start_price;
            items[i].bidders_count = 0;
            items[i].bidders = NULL;
            return;
        }
    }

    printf("Error: Maximum number of items reached.\n");
}

void placeBid(char *name, int bid_amount) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            Bidder *new_bidder = (Bidder *)malloc(sizeof(Bidder));
            new_bidder->name[0] = '\0';
            strcpy(new_bidder->name, name);
            new_bidder->bid_amount = bid_amount;
            new_bidder->next = items[i].bidders;
            items[i].bidders = new_bidder;
            items[i].current_price = bid_amount;
            items[i].bidders_count++;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void showBids(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Bids for item '%s':\n", items[i].name);
            Bidder *bidder = items[i].bidders;
            while (bidder) {
                printf("  %s: %d\n", bidder->name, bidder->bid_amount);
                bidder = bidder->next;
            }
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    initializeItems();

    addItem("Gold Watch", 1000);
    addItem("Diamond Ring", 2000);
    addItem("Antique Clock", 500);

    placeBid("John Doe", 1200);
    placeBid("Jane Doe", 1400);
    placeBid("Bill Smith", 1600);

    showBids("Gold Watch");

    return 0;
}