//Falcon-180B DATASET v1.0 Category: Digital Auction System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the item to be auctioned
typedef struct {
    char name[50];
    int value;
} Item;

// Function to generate a random item
Item generateItem() {
    Item item;
    strcpy(item.name, "Verona's Finest ");
    item.value = rand() % 100 + 1;
    return item;
}

// Function to print the item details
void printItem(Item item) {
    printf("Item Name: %s\n", item.name);
    printf("Item Value: %d\n", item.value);
}

// Function to simulate a bid
void bid(Item item, int bidAmount, char* bidderName) {
    printf("%s has placed a bid of %d for %s\n", bidderName, bidAmount, item.name);
    if (bidAmount > item.value) {
        item.value = bidAmount;
        printf("%s is now the highest bidder with a bid of %d\n", bidderName, bidAmount);
    } else {
        printf("%s's bid is too low\n", bidderName);
    }
}

// Function to check if the auction is over
int isAuctionOver(Item item, int currentTime) {
    if (currentTime - item.value > 60) {
        return 1; // Auction is over
    } else {
        return 0; // Auction is still ongoing
    }
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator with the current time

    Item item = generateItem(); // Generate a random item
    printItem(item); // Print the item details

    int currentTime = 0; // Initialize the current time to 0
    while (!isAuctionOver(item, currentTime)) { // Loop until the auction is over
        printf("Current time: %d seconds\n", currentTime);
        bid(item, rand() % 100 + 1, "Romeo"); // Place a bid from Romeo
        bid(item, rand() % 100 + 1, "Juliet"); // Place a bid from Juliet
        currentTime++; // Increment the current time by 1 second
    }

    printf("The auction for %s is now over\n", item.name);
    printf("The highest bid was %d by %s\n", item.value, "Juliet"); // Juliet wins the auction

    return 0;
}