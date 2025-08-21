//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int bid;
    int increment;
    int currentPrice;
    int timeLeft;
    int winner;
} Auction;

int main() {
    Auction auction;
    int maxBid = 0;
    int priceIncrement = 1;
    int timeLeft = 60;
    int winner = -1;
    int i = 0;

    srand(time(NULL));

    auction.bid = 0;
    auction.increment = priceIncrement;
    auction.currentPrice = 0;
    auction.timeLeft = timeLeft;
    auction.winner = -1;

    while (auction.currentPrice < maxBid) {
        printf("Current Price: %d\n", auction.currentPrice);
        printf("Time Left: %d seconds\n", auction.timeLeft);
        printf("Max Bid: %d\n", maxBid);
        printf("Price Increment: %d\n", auction.increment);

        fflush(stdout);
        char choice;
        scanf("%c", &choice);

        if (choice == 'b') {
            auction.bid = scanf("%d", &auction.bid);
            if (auction.bid > maxBid) {
                maxBid = auction.bid;
                printf("New max bid: %d\n", maxBid);
            }
        } else if (choice == 'i') {
            auction.increment = scanf("%d", &auction.increment);
            if (auction.increment < priceIncrement) {
                auction.increment = priceIncrement;
                printf("Price increment cannot be less than %d\n", priceIncrement);
            }
        } else if (choice == 't') {
            auction.timeLeft = scanf("%d", &auction.timeLeft);
            if (auction.timeLeft < 0) {
                auction.timeLeft = 0;
                printf("Time left cannot be negative\n");
            }
        } else if (choice == 'q') {
            break;
        }

        if (auction.timeLeft == 0) {
            if (auction.bid > maxBid) {
                maxBid = auction.bid;
                winner = i;
            }
            break;
        }

        i++;
    }

    if (winner == -1) {
        printf("No winner\n");
    } else {
        printf("Winner: %d\n", winner);
    }

    return 0;
}