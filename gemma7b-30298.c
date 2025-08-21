//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int startingBid;
    int currentBid;
    int numBids;
} Item;

Item items[MAX_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].startingBid = 0;
        items[i].currentBid = 0;
        items[i].numBids = 0;
    }
}

void addItem(char *name, int startingBid) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].startingBid = startingBid;
            items[i].currentBid = startingBid;
            items[i].numBids = 0;
            return;
        }
    }

    printf("Error: No more items can be added.\n");
}

void placeBid(char *name, int bid) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            if (bid > items[i].currentBid) {
                items[i].currentBid = bid;
                items[i].numBids++;
                printf("Your bid has been placed.\n");
            } else {
                printf("Error: Your bid is not higher than the current bid.\n");
            }
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    initializeItems();

    addItem("Painting", 50);
    addItem("Sculpture", 20);
    addItem("Antique clock", 75);

    placeBid("John Doe", 60);
    placeBid("Jane Doe", 80);
    placeBid("Peter Pan", 40);

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: Current bid %d, Number of bids %d\n", items[i].name, items[i].currentBid, items[i].numBids);
    }

    return 0;
}