//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define maximum bid amount and minimum bid increment
#define MAX_BID 10000
#define MIN_INCREMENT 100

// Define an array to hold bidder names
char* bidder_names[5];

// Function to print out all bidder names
void print_bidder_names() {
    for (int i = 0; i < 5; i++) {
        printf("%s, ", bidder_names[i]);
    }
    printf("\n");
}

// Function to handle bid increment
void increment_bid(int bid_id, int bid_amount) {
    if (bid_amount <= 0 || bid_amount > MAX_BID) {
        printf("Invalid bid amount. Please enter a valid bid amount.\n");
        return;
    }
    if (bid_amount < MIN_INCREMENT) {
        printf("Minimum bid increment of %d required.\n", MIN_INCREMENT);
        return;
    }
    int current_bid = get_current_bid(bid_id);
    int new_bid = current_bid + bid_amount;
    set_current_bid(bid_id, new_bid);
}

// Function to get the current bid amount for a bidder
int get_current_bid(int bid_id) {
    int current_bid = 0;
    for (int i = 0; i < 5; i++) {
        if (bidder_names[i][0] == bid_id) {
            current_bid = bidder_names[i][2];
        }
    }
    return current_bid;
}

// Function to set the current bid amount for a bidder
void set_current_bid(int bid_id, int bid_amount) {
    for (int i = 0; i < 5; i++) {
        if (bidder_names[i][0] == bid_id) {
            bidder_names[i][2] = bid_amount;
            return;
        }
    }
}

// Function to add a new bidder
void add_bidder() {
    printf("Please enter bidder name: ");
    char bidder_name[20];
    fgets(bidder_name, 20, stdin);
    strtok(bidder_name, "\n");
    strtok(bidder_name, " ");
    strcpy(bidder_names[5], bidder_name);
    printf("Bidder name added: %s\n", bidder_name);
}

// Function to handle bidding
void bid() {
    printf("Please enter your bid amount: ");
    int bid_amount;
    scanf("%d", &bid_amount);
    int bid_id = get_bidder_id(bidder_names);
    increment_bid(bid_id, bid_amount);
}

// Function to get the bidder ID for a bidder
int get_bidder_id(char* bidder_name) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(bidder_name, bidder_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to handle end of bidding
void end_bidding() {
    int max_bid = 0;
    int max_bid_id = 0;
    for (int i = 0; i < 5; i++) {
        if (bidder_names[i][2] > max_bid) {
            max_bid = bidder_names[i][2];
            max_bid_id = i;
        }
    }
    printf("Highest bid: %d\n", max_bid);
    printf("Winning bidder: %s\n", bidder_names[max_bid_id]);
}

int main() {
    srand(time(0));

    // Add some initial bidders
    add_bidder();
    add_bidder();
    add_bidder();
    add_bidder();
    add_bidder();

    // Start the bidding
    while (1) {
        int choice;
        printf("Enter 1 to place a bid\n");
        printf("Enter 2 to end bidding\n");
        printf("Enter any other key to exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            bid();
        } else if (choice == 2) {
            end_bidding();
            break;
        } else {
            printf("Exiting...\n");
            break;
        }
    }

    return 0;
}