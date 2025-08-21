//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIDS 100
#define MAX_BIDDERS 100

// This struct represents a bidder
typedef struct bidder_t {
    char name[100];
    int bid;
} bidder_t;

// This array contains all the bidders
bidder_t bidders[MAX_BIDDERS];

int main() {
    int i, bids;
    char name[100];

    // Initialize all the bidders to 0
    for(i = 0; i < MAX_BIDDERS; i++) {
        strcpy(bidders[i].name, "");
        bidders[i].bid = 0;
    }

    // Get the name and bid of the first bidder
    printf("Enter name of bidder 1: ");
    gets(name);
    printf("Enter bid of bidder 1: ");
    scanf("%d", &bidders[0].bid);

    // Get the name and bid of the second bidder
    printf("Enter name of bidder 2: ");
    gets(name);
    printf("Enter bid of bidder 2: ");
    scanf("%d", &bidders[1].bid);

    // Get the name and bid of the remaining bidders
    for(i = 2; i < MAX_BIDDERS; i++) {
        strcpy(name, "");
        printf("Enter name of bidder %d: ", i);
        gets(name);
        printf("Enter bid of bidder %d: ", i);
        scanf("%d", &bidders[i].bid);
    }

    // Print the list of bidders and their bids
    printf("\nBidders and their bids:\n");
    for(i = 0; i < MAX_BIDDERS; i++) {
        printf("%s: %d\n", bidders[i].name, bidders[i].bid);
    }

    // Sort the bidders by their bid
    for(i = 0; i < MAX_BIDDERS - 1; i++) {
        for(bids = i + 1; bids < MAX_BIDDERS; bids++) {
            if(bidders[i].bid < bidders[bids].bid) {
                bidder_t temp = bidders[i];
                bidders[i] = bidders[bids];
                bidders[bids] = temp;
            }
        }
    }

    // Print the sorted list of bidders
    printf("\nSorted bidders by bid:\n");
    for(i = 0; i < MAX_BIDDERS; i++) {
        printf("%s: %d\n", bidders[i].name, bidders[i].bid);
    }

    return 0;
}