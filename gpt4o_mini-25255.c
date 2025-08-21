//GPT-4o-mini DATASET v1.0 Category: Digital Auction System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BIDDERS 10
#define MAX_ITEMS 5
#define BID_INCREMENT 10

typedef struct {
    char name[50];
    float current_bid;
} Bidder;

typedef struct {
    char item_name[50];
    float starting_price;
    Bidder *highest_bidder;
} Item;

Item items[MAX_ITEMS];
Bidder bidders[MAX_BIDDERS];
int num_bidders = 0;
int auction_running = 1;

void initialize_items(){
    strcpy(items[0].item_name, "Neon Sword");
    items[0].starting_price = 100.0;
    items[0].highest_bidder = NULL;

    strcpy(items[1].item_name, "Glogg Pill");
    items[1].starting_price = 50.0;
    items[1].highest_bidder = NULL;

    strcpy(items[2].item_name, "Holo-Mask");
    items[2].starting_price = 120.0;
    items[2].highest_bidder = NULL;

    strcpy(items[3].item_name, "Cybernetic Arm");
    items[3].starting_price = 250.0;
    items[3].highest_bidder = NULL;

    strcpy(items[4].item_name, "Energy Drink");
    items[4].starting_price = 20.0;
    items[4].highest_bidder = NULL;
}

void add_bidder(char *name) {
    if(num_bidders < MAX_BIDDERS) {
        strcpy(bidders[num_bidders].name, name);
        bidders[num_bidders].current_bid = 0.0;
        num_bidders++;
    } else {
        printf("Max bidders reached. Cannot add more.\n");
    }
}

void display_auction_items() {
    printf("=== Current Auction Items ===\n");
    for(int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s starting at $%.2f\n", i + 1, items[i].item_name, items[i].starting_price);
        if(items[i].highest_bidder != NULL) {
            printf("   Current highest bid by %s: $%.2f\n", items[i].highest_bidder->name, items[i].highest_bidder->current_bid);
        } else {
            printf("   No bids yet.\n");
        }
    }
    printf("=============================\n");
}

void place_bid(int item_index, int bidder_index, float bid_amount) {
    if(bid_amount <= items[item_index].starting_price + (items[item_index].highest_bidder ? (items[item_index].highest_bidder->current_bid + BID_INCREMENT) : 0)) {
        printf("Bid of $%.2f is too low for %s.\n", bid_amount, items[item_index].item_name);
        return;
    }

    items[item_index].highest_bidder = &bidders[bidder_index];
    items[item_index].highest_bidder->current_bid = bid_amount;

    printf("%s successfully bids $%.2f on %s!\n", bidders[bidder_index].name, bid_amount, items[item_index].item_name);
}

void end_auction() {
    for(int i = 0; i < MAX_ITEMS; i++) {
        if(items[i].highest_bidder != NULL) {
            printf("Auction for %s won by %s at $%.2f\n", items[i].item_name, items[i].highest_bidder->name, items[i].highest_bidder->current_bid);
        } else {
            printf("No bids received for %s.\n", items[i].item_name);
        }
    }
    auction_running = 0;
}

void auction_interface() {
    while(auction_running) {
        display_auction_items();

        char action[10];
        printf("Enter action (bid / end): ");
        scanf("%s", action);

        if(strcmp(action, "bid") == 0) {
            int item_num, bidder_num;
            float bid_amount;

            printf("Enter item number and your bidder number: ");
            scanf("%d %d", &item_num, &bidder_num);
            printf("Enter your bid amount: ");
            scanf("%f", &bid_amount);

            if(item_num >= 1 && item_num <= MAX_ITEMS && bidder_num >= 1 && bidder_num <= num_bidders) {
                place_bid(item_num - 1, bidder_num - 1, bid_amount);
            } else {
                printf("Invalid item or bidder number!\n");
            }
        } else if(strcmp(action, "end") == 0) {
            end_auction();
        } else {
            printf("Unknown action!\n");
        }
    }
}

int main() {
    initialize_items();
    add_bidder("NeonNinja");
    add_bidder("CyberQueen");
    add_bidder("TechnoWarrior");
    
    auction_interface();

    return 0;
}