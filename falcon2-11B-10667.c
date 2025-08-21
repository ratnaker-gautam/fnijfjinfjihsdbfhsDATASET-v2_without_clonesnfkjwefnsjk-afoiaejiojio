//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_BIDS 100
#define MAX_BIDDERS 100
#define MAX_ITEMS 100
#define MAX_ITEMS_PER_BIDDER 100

#define YES 1
#define NO 0

// Struct to store bidder information
typedef struct bidder {
    char name[50];
    int bids[MAX_ITEMS_PER_BIDDER];
    int num_bids;
} bidder;

// Struct to store item information
typedef struct item {
    char name[50];
    int price;
} item;

// Global variables
int num_bidders;
int num_items;
bidder bidder_info[MAX_BIDDERS];
item item_info[MAX_ITEMS];

void handle_SIGINT(int signum) {
    printf("Program terminated by user.\n");
    exit(0);
}

void print_menu() {
    printf("1. Add bidder\n2. Add item\n3. Place bid\n4. Print bidder's bids\n5. Print item prices\n6. End auction\n");
}

void add_bidder() {
    printf("Enter bidder's name: ");
    fgets(bidder_info[num_bidders].name, sizeof(bidder_info[num_bidders].name), stdin);
    strcpy(bidder_info[num_bidders].name, "Anonymous");

    printf("Enter number of bids: ");
    scanf("%d", &bidder_info[num_bidders].num_bids);
    for (int i = 0; i < bidder_info[num_bidders].num_bids; i++) {
        printf("Enter item name and price (separated by space): ");
        fgets(item_info[i].name, sizeof(item_info[i].name), stdin);
        fgets(item_info[i].name, sizeof(item_info[i].name), stdin);
        sscanf(item_info[i].name, "%s %d", item_info[i].name, &item_info[i].price);
    }
    num_bidders++;
}

void add_item() {
    printf("Enter item name and price (separated by space): ");
    fgets(item_info[num_items].name, sizeof(item_info[num_items].name), stdin);
    fgets(item_info[num_items].name, sizeof(item_info[num_items].name), stdin);
    sscanf(item_info[num_items].name, "%s %d", item_info[num_items].name, &item_info[num_items].price);
    num_items++;
}

void place_bid() {
    printf("Enter bidder's name: ");
    fgets(bidder_info[num_bidders].name, sizeof(bidder_info[num_bidders].name), stdin);
    strcpy(bidder_info[num_bidders].name, "Anonymous");

    printf("Enter item name and price (separated by space): ");
    fgets(item_info[num_items].name, sizeof(item_info[num_items].name), stdin);
    fgets(item_info[num_items].name, sizeof(item_info[num_items].name), stdin);
    sscanf(item_info[num_items].name, "%s %d", item_info[num_items].name, &item_info[num_items].price);

    int bidder_id = -1;
    for (int i = 0; i < num_bidders; i++) {
        if (strcmp(bidder_info[i].name, bidder_info[num_bidders].name) == 0) {
            bidder_id = i;
            break;
        }
    }
    if (bidder_id == -1) {
        printf("Invalid bidder name.\n");
        return;
    }

    for (int i = 0; i < bidder_info[bidder_id].num_bids; i++) {
        if (strcmp(item_info[num_items].name, bidder_info[bidder_id].bids[i]) == 0) {
            printf("Bidder already placed a bid on this item.\n");
            return;
        }
    }

    bidder_info[bidder_id].bids[bidder_info[bidder_id].num_bids] = item_info[num_items].name;
    bidder_info[bidder_id].num_bids++;
    printf("Bid placed successfully.\n");
}

void print_bids() {
    for (int i = 0; i < num_bidders; i++) {
        printf("%s:\n", bidder_info[i].name);
        for (int j = 0; j < bidder_info[i].num_bids; j++) {
            printf("Item: %s, Price: %d\n", item_info[j].name, item_info[j].price);
        }
    }
}

void print_item_prices() {
    for (int i = 0; i < num_items; i++) {
        printf("Item: %s, Price: %d\n", item_info[i].name, item_info[i].price);
    }
}

void end_auction() {
    printf("Auction ended.\n");
}

int main() {
    signal(SIGINT, handle_SIGINT);

    print_menu();

    while (1) {
        char choice = 'N';
        printf("Enter your choice: ");
        fgets(&choice, 1, stdin);
        choice = toupper(choice);

        if (choice == '1') {
            add_bidder();
        } else if (choice == '2') {
            add_item();
        } else if (choice == '3') {
            place_bid();
        } else if (choice == '4') {
            print_bids();
        } else if (choice == '5') {
            print_item_prices();
        } else if (choice == '6') {
            end_auction();
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}