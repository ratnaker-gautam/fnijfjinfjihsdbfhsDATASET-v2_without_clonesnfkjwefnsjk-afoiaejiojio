//Falcon2-11B DATASET v1.0 Category: Digital Auction System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variable to store the highest bid
int highestBid = 0;

// Function to handle the auction process
void auctionProcess()
{
    int bids[100]; // Array to store all bids
    int currentBid = 0; // Current bid
    int increment = 10; // Bid increment

    // Loop until the highest bid is reached
    while (currentBid < highestBid)
    {
        // Print current bid and increment
        printf("Current bid is %d\n", currentBid);

        // Get a new bid from the user
        scanf("%d", &currentBid);

        // Check if the new bid is higher than the highest bid
        if (currentBid > highestBid)
        {
            // Update the highest bid
            highestBid = currentBid;

            // Reset the current bid
            currentBid = 0;
        }

        // Check if the new bid is higher than the current bid
        if (currentBid > highestBid)
        {
            // Reset the current bid
            currentBid = 0;
        }

        // Increment the current bid by the bid increment
        currentBid += increment;
    }

    // Print the highest bid
    printf("Highest bid is %d\n", highestBid);
}

// Function to start the auction process
int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Start the auction process
    auctionProcess();

    return 0;
}