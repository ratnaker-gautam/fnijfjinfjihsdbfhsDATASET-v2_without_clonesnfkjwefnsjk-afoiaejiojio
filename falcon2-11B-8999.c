//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define the maximum number of bids
    int maxBids = 10;
    
    // Array to store the bids
    int bids[maxBids];
    
    // Array to store the highest bid
    int highestBid = 0;
    
    // Variable to store the winner of the auction
    int winner = 0;
    
    // Function to simulate a bid
    void bid() {
        // Get the bid from the user
        int bid;
        printf("Enter your bid: ");
        scanf("%d", &bid);
        
        // Check if the bid is within the maximum number of bids
        if (bids[bid]!= 0) {
            printf("Invalid bid. Maximum bids reached.\n");
            return;
        }
        
        // Check if the bid is higher than the highest bid
        if (bid > highestBid) {
            highestBid = bid;
            winner = bid;
        }
        
        // Store the bid in the array
        bids[bid] = 1;
    }
    
    // Function to simulate the auction
    void auction() {
        // Simulate the bidding process
        printf("Welcome to the auction!\n");
        printf("Please enter your bids:\n");
        for (int i = 1; i <= maxBids; i++) {
            bid();
        }
        
        // Print the highest bid and the winner
        printf("Highest bid: %d\n", highestBid);
        printf("Winner: %d\n", winner);
    }
    
    // Call the auction function to start the auction
    auction();
    
    return 0;
}