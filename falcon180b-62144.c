//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of fortunes
#define NUM_FORTUNES 20

// Define the fortunes
char *fortunes[NUM_FORTUNES] = {
    "Your love life will be full of surprises this month.",
    "You will meet someone special very soon.",
    "Love is in the air for you, be open to it.",
    "Your heart will lead you to your soulmate.",
    "A romantic encounter is in your near future.",
    "You will receive a love letter or message unexpectedly.",
    "Your current relationship will deepen and become more fulfilling.",
    "A long-lost love will come back into your life.",
    "You will experience a moment of pure bliss with your partner.",
    "Your love will be tested, but will come out stronger.",
    "You will have a romantic getaway with your significant other.",
    "Your communication with your partner will improve greatly.",
    "Your love will inspire others around you.",
    "You will have a romantic dinner under the stars.",
    "Your love life will be filled with passion and excitement.",
    "You will find love in an unexpected place.",
    "Your heart will be healed from past wounds.",
    "Your love will be a shining example for others to follow.",
    "You will have a romantic proposal or declaration of love."
};

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    int fortuneIndex; // Index to store the randomly selected fortune
    
    // Print a romantic introduction
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I am here to guide you on your path of love and romance.\n");
    printf("Close your eyes, take a deep breath, and let your heart lead you.\n");
    printf("When you are ready, press enter to receive your fortune.\n");
    
    // Get user input
    getchar();
    
    // Generate a random fortune index
    fortuneIndex = rand() % NUM_FORTUNES;
    
    // Print the selected fortune
    printf("\nYour fortune is:\n");
    printf("%s\n", fortunes[fortuneIndex]);
    
    return 0;
}