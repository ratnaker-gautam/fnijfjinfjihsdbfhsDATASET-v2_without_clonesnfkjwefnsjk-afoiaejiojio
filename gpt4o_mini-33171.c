//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

const char *fortunes[MAX_FORTUNES] = {
    "A thrilling time is in your immediate future.",
    "Your charm is contagious.",
    "You will soon embark on a business venture.",
    "A friend will bring you good news.",
    "Be cautious with your decisions today.",
    "An unexpected encounter will change your life.",
    "Keep your dreams alive; they hold the key to success.",
    "Good things come to those who wait.",
    "You will discover a hidden talent.",
    "A smile is your best accessory today."
};

void displayGreeting() {
    printf("=======================================\n");
    printf("      Welcome to the Fortune Teller!  \n");
    printf("=======================================\n");
    printf("Reveal the secrets of your future!\n");
    printf("Press any key to get your fortune...\n");
}

void getFortune() {
    int randomIndex = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[randomIndex]);
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    displayGreeting();

    // Wait for user input to proceed
    getchar();

    // Deliver a fortune
    getFortune();

    printf("=======================================\n");
    printf("        Thank you for using the        \n");
    printf("           Fortune Teller.             \n");
    printf("=======================================\n");

    return 0;
}