//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int start_price;
    int current_price;
    int num_bids;
} Item;

Item items[MAX_ITEMS];

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].start_price = 0;
        items[i].current_price = 0;
        items[i].num_bids = 0;
    }
}

void add_item(char *name, int start_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].start_price = start_price;
            items[i].current_price = start_price;
            items[i].num_bids = 0;
            return;
        }
    }

    printf("Error: item limit exceeded.\n");
}

void bid_on_item(char *name, int bid_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].num_bids++;
            if (bid_price > items[i].current_price) {
                items[i].current_price = bid_price;
            }
            printf("Bid placed for item '%s' at price %d.\n", items[i].name, items[i].current_price);
            return;
        }
    }

    printf("Error: item not found.\n");
}

int main() {
    initialize_items();

    add_item("Laptop", 500);
    add_item("Smartphone", 200);
    add_item("Watch", 100);

    bid_on_item("Laptop", 600);
    bid_on_item("Smartphone", 250);
    bid_on_item("Watch", 120);

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item: %s, Start Price: %d, Current Price: %d, Number of Bids: %d\n", items[i].name, items[i].start_price, items[i].current_price, items[i].num_bids);
    }

    return 0;
}