//Gemma-7B DATASET v1.0 Category: Digital Auction System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int starting_price;
    int current_price;
    int num_bids;
} Item;

Item items[MAX_ITEMS];

void init_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].starting_price = 0;
        items[i].current_price = 0;
        items[i].num_bids = 0;
    }
}

void add_item(char *name, int starting_price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].starting_price = starting_price;
            items[i].current_price = starting_price;
            items[i].num_bids = 0;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void place_bid(char *name, int bid) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(name, items[i].name) == 0) {
            items[i].num_bids++;
            if (bid > items[i].current_price) {
                items[i].current_price = bid;
            }
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void print_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: %d, %d bids\n", items[i].name, items[i].current_price, items[i].num_bids);
    }
}

int main() {
    init_items();

    add_item("Gold Ring", 50);
    add_item("Silver Chain", 20);
    add_item("Diamond Bracelet", 100);

    place_bid("John Doe", 60);
    place_bid("Jane Doe", 30);
    place_bid("Peter Pan", 70);

    print_items();

    return 0;
}