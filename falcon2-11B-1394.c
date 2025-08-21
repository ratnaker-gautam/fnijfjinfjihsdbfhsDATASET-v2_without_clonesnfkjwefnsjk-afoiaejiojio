//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed random number generator
    int num_bids = 5; // number of bids to generate
    int max_bid = 100; // maximum bid amount

    // create a vector to hold bids
    int bids[num_bids];

    // generate random bids
    for (int i = 0; i < num_bids; i++) {
        bids[i] = rand() % (max_bid - 1) + 1; // generate a random bid within the range
    }

    // print out the bids
    printf("Bids: ");
    for (int i = 0; i < num_bids; i++) {
        printf("%d ", bids[i]);
    }
    printf("\n");

    // sort the bids in descending order
    for (int i = 0; i < num_bids - 1; i++) {
        for (int j = 0; j < num_bids - i - 1; j++) {
            if (bids[j] < bids[j + 1]) {
                int temp = bids[j];
                bids[j] = bids[j + 1];
                bids[j + 1] = temp;
            }
        }
    }

    // print out the sorted bids
    printf("Sorted Bids: ");
    for (int i = 0; i < num_bids; i++) {
        printf("%d ", bids[i]);
    }
    printf("\n");

    // find the highest bid
    int highest_bid = 0;
    for (int i = 0; i < num_bids; i++) {
        if (bids[i] > highest_bid) {
            highest_bid = bids[i];
        }
    }

    // print out the highest bid
    printf("Highest Bid: %d\n", highest_bid);

    return 0;
}