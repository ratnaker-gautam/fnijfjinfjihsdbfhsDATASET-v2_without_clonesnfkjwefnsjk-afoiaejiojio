//Code Llama-13B DATASET v1.0 Category: Digital Auction System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BIDS 10

typedef struct {
    int bidder_id;
    int bid_amount;
} Bid;

int main() {
    srand(time(NULL));

    Bid bids[MAX_BIDS];
    int num_bids = 0;

    while (num_bids < MAX_BIDS) {
        int bidder_id = rand() % 1000 + 1;
        int bid_amount = rand() % 1000 + 1;

        if (num_bids == 0) {
            bids[num_bids].bidder_id = bidder_id;
            bids[num_bids].bid_amount = bid_amount;
            num_bids++;
        } else {
            int i = 0;
            while (i < num_bids) {
                if (bids[i].bid_amount < bid_amount) {
                    for (int j = num_bids; j > i; j--) {
                        bids[j] = bids[j - 1];
                    }
                    bids[i].bidder_id = bidder_id;
                    bids[i].bid_amount = bid_amount;
                    num_bids++;
                    break;
                }
                i++;
            }
            if (i == num_bids) {
                bids[num_bids].bidder_id = bidder_id;
                bids[num_bids].bid_amount = bid_amount;
                num_bids++;
            }
        }
    }

    printf("The winning bidder is %d with a bid amount of %d.\n", bids[num_bids - 1].bidder_id, bids[num_bids - 1].bid_amount);

    return 0;
}