//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random number between 0 and 4
int randomFortune() {
    srand(time(NULL)); // Seed with current time to get random numbers
    int randomNumber = rand() % 5; // Generate random number between 0 and 4
    return randomNumber;
}

// Function to tell fortune based on random number
void tellFortune() {
    int fortuneNumber = randomFortune();

    // Fortunes based on random number
    switch (fortuneNumber) {
        case 0:
            printf("You are about to discover a hidden treasure!\n");
            printf("Your luck is on the rise!\n");
            break;
        case 1:
            printf("Your love life is about to bloom!\n");
            printf("You will find happiness and joy!\n");
            break;
        case 2:
            printf("You will receive an unexpected gift!\n");
            printf("Good things are coming your way!\n");
            break;
        case 3:
            printf("Prepare for a journey of self-discovery!\n");
            printf("You will learn something new about yourself!\n");
            break;
        case 4:
            printf("Your creativity will be unleashed!\n");
            printf("Get ready to produce some amazing work!\n");
            break;
        default:
            printf("Unexpected fortune: %d\n", fortuneNumber);
            break;
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Call fortune telling function
    tellFortune();

    return 0;
}