//GEMINI-pro DATASET v1.0 Category: Digital Auction System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BIDS 10

typedef struct {
    int id;
    char name[50];
    char description[200];
    float starting_price;
    float current_price;
    int num_bids;
    struct bid {
        int id;
        char name[50];
        float amount;
    } bids[MAX_BIDS];
} item;

int main() {
    // Initialize items
    item items[MAX_ITEMS];
    int num_items = 0;

    // Add some sample items
    item item1 = {
        .id = 1,
        .name = "Mona Lisa",
        .description = "A masterpiece by Leonardo da Vinci",
        .starting_price = 1000000.0f,
        .num_bids = 0
    };
    items[num_items++] = item1;

    item item2 = {
        .id = 2,
        .name = "Starry Night",
        .description = "A masterpiece by Vincent van Gogh",
        .starting_price = 800000.0f,
        .num_bids = 0
    };
    items[num_items++] = item2;

    item item3 = {
        .id = 3,
        .name = "The Scream",
        .description = "A masterpiece by Edvard Munch",
        .starting_price = 1200000.0f,
        .num_bids = 0
    };
    items[num_items++] = item3;

    // Start the auction
    while (1) {
        // Display the list of items
        printf("Items for auction:\n");
        for (int i = 0; i < num_items; i++) {
            printf("%d. %s - %.2f\n", items[i].id, items[i].name, items[i].current_price);
        }

        // Get the user's input
        int item_id;
        float bid_amount;
        printf("Enter the ID of the item you want to bid on: ");
        scanf("%d", &item_id);
        printf("Enter your bid amount: ");
        scanf("%f", &bid_amount);

        // Find the item
        item *item = NULL;
        for (int i = 0; i < num_items; i++) {
            if (items[i].id == item_id) {
                item = &items[i];
                break;
            }
        }

        // Check if the item is valid
        if (item == NULL) {
            printf("Invalid item ID\n");
            continue;
        }

        // Check if the bid is valid
        if (bid_amount <= item->current_price) {
            printf("Bid amount must be greater than the current price\n");
            continue;
        }

        // Add the bid to the item
        item->bids[item->num_bids].id = item->num_bids + 1;
        strcpy(item->bids[item->num_bids].name, "Your Name");
        item->bids[item->num_bids].amount = bid_amount;
        item->num_bids++;

        // Update the current price of the item
        item->current_price = bid_amount;

        // Check if the auction is over
        int num_bids = 0;
        for (int i = 0; i < num_items; i++) {
            num_bids += items[i].num_bids;
        }
        if (num_bids == 0) {
            break;
        }
    }

    // Display the winning bids
    printf("Winning bids:\n");
    for (int i = 0; i < num_items; i++) {
        if (items[i].num_bids > 0) {
            printf("%d. %s - %.2f (Bid by %s)\n", items[i].id, items[i].name, items[i].current_price, items[i].bids[items[i].num_bids - 1].name);
        }
    }

    return 0;
}