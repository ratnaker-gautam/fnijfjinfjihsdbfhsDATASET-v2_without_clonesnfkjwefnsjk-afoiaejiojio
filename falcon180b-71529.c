//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define MAX_BIDDERS 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_BIDDER_NAME_LENGTH 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int starting_price;
    int current_price;
    int highest_bidder;
    bool is_sold;
} item_t;

typedef struct {
    char name[MAX_BIDDER_NAME_LENGTH];
    int id;
} bidder_t;

int main() {
    srand(time(NULL));

    // Initialize items
    item_t items[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        items[i].name[strlen(items[i].name) - 1] = '0' + i;
        items[i].starting_price = rand() % 1000;
        items[i].current_price = items[i].starting_price;
        items[i].highest_bidder = -1;
        items[i].is_sold = false;
    }

    // Initialize bidders
    bidder_t bidders[MAX_BIDDERS];
    int num_bidders = 0;

    // Add bidders
    while (num_bidders < MAX_BIDDERS) {
        bidder_t bidder;
        printf("Enter bidder name: ");
        scanf("%s", bidder.name);
        strcpy(bidders[num_bidders].name, bidder.name);
        bidders[num_bidders].id = num_bidders + 1;
        num_bidders++;
    }

    // Start auction
    int current_item = 0;
    while (!items[current_item].is_sold) {
        printf("\nAuctioning item: %s\n", items[current_item].name);
        printf("Starting price: $%d\n", items[current_item].starting_price);
        printf("Current price: $%d\n", items[current_item].current_price);
        printf("Highest bidder: ");
        if (items[current_item].highest_bidder == -1) {
            printf("None\n");
        } else {
            printf("%s\n", bidders[items[current_item].highest_bidder - 1].name);
        }

        int bid_amount;
        int bidder_id;
        printf("Enter your bid amount: ");
        scanf("%d", &bid_amount);
        printf("Enter your bidder ID: ");
        scanf("%d", &bidder_id);

        for (int i = 0; i < num_bidders; i++) {
            if (bidders[i].id == bidder_id) {
                if (bid_amount > items[current_item].current_price) {
                    items[current_item].current_price = bid_amount;
                    items[current_item].highest_bidder = i + 1;
                }
                break;
            }
        }

        if (items[current_item].current_price >= items[current_item].starting_price) {
            items[current_item].is_sold = true;
            printf("Item sold to bidder %s for $%d\n", bidders[items[current_item].highest_bidder - 1].name, items[current_item].current_price);
        }

        current_item = (current_item + 1) % MAX_ITEMS;
    }

    return 0;
}