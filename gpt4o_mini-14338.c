//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_BIDS 100

typedef struct {
    int id;
    char name[50];
    float starting_price;
    float current_price;
    int bids_count;
    int is_active;
} Item;

typedef struct {
    int item_id;
    char bidder_name[50];
    float bid_amount;
    time_t bid_time;
} Bid;

Item items[MAX_ITEMS];
Bid bids[MAX_BIDS];
int item_count = 0;
int bid_count = 0;

void initialize_items() {
    // Initialize some sample items
    strcpy(items[item_count].name, "Antique Vase");
    items[item_count].starting_price = 100.0;
    items[item_count].current_price = 100.0;
    items[item_count].id = ++item_count;
    items[item_count - 1].is_active = 1;

    strcpy(items[item_count].name, "Vintage Clock");
    items[item_count].starting_price = 150.0;
    items[item_count].current_price = 150.0;
    items[item_count].id = ++item_count;
    items[item_count - 1].is_active = 1;

    strcpy(items[item_count].name, "Modern Painting");
    items[item_count].starting_price = 200.0;
    items[item_count].current_price = 200.0;
    items[item_count].id = ++item_count;
    items[item_count - 1].is_active = 1;
}

void display_items() {
    printf("\nAvailable Items for Auction:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < item_count; i++) {
        if (items[i].is_active) {
            printf("Item ID: %d, Name: %s, Starting Price: %.2f, Current Price: %.2f\n",
                   items[i].id, items[i].name, items[i].starting_price, items[i].current_price);
        }
    }
    printf("----------------------------------------------------\n");
}

void place_bid() {
    int item_id;
    char bidder_name[50];
    float bid_amount;

    printf("Enter your name: ");
    scanf("%s", bidder_name);
    printf("Enter the Item ID you want to bid on: ");
    scanf("%d", &item_id);

    if (item_id < 1 || item_id > item_count || !items[item_id - 1].is_active) {
        printf("Invalid item ID. Please try again.\n");
        return;
    }

    printf("Enter your bid amount: ");
    scanf("%f", &bid_amount);

    if (bid_amount <= items[item_id - 1].current_price) {
        printf("Bid amount must be greater than the current price of %.2f.\n", items[item_id - 1].current_price);
        return;
    }

    bids[bid_count].item_id = item_id;
    strcpy(bids[bid_count].bidder_name, bidder_name);
    bids[bid_count].bid_amount = bid_amount;
    bids[bid_count].bid_time = time(NULL);
    bid_count++;

    items[item_id - 1].current_price = bid_amount;
    printf("Your bid of %.2f on item '%s' has been placed successfully!\n",
           bid_amount, items[item_id - 1].name);
}

void end_auction() {
    printf("\nAuction Results:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < item_count; i++) {
        if (items[i].is_active) {
            printf("Item: %s, Final Price: %.2f\n",
                   items[i].name, items[i].current_price);
        }
    }
    printf("----------------------------------------------------\n");

    // Deactivate all items after auction ends
    for (int i = 0; i < item_count; i++) {
        items[i].is_active = 0;
    }
}

int main() {
    int choice;

    initialize_items();

    while (1) {
        printf("\nDigital Auction System\n");
        printf("1. Display Items\n");
        printf("2. Place Bid\n");
        printf("3. End Auction\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_items();
                break;
            case 2:
                place_bid();
                break;
            case 3:
                end_auction();
                break;
            case 4:
                printf("Exiting the Auction System. Thank you for participating!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}