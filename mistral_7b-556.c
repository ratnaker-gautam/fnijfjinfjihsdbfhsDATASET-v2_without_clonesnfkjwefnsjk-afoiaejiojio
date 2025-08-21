//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MIN_FORTUNES 1

char fortunes[MAX_FORTUNES][80] = {
    "May your dreams light your way through the shadows.",
    "The stars align in your favor.",
    "The universe conspires to bring you joy.",
    "Fortune favors the bold.",
    "Your courage will be rewarded.",
    "Your journey will be filled with wondrous discoveries.",
    "You will find great treasure.",
    "Your destiny awaits.",
    "The future holds great promise for you.",
    "May serendipity be your constant companion."
};

int main() {
    int randNum, i;
    time_t t;

    srand((unsigned)time(&t)); // Seed random number generator

    printf("\n--------------------------------------------\n");
    printf("| Welcome to the Automated Fortune Teller! |\n");
    printf("--------------------------------------------|\n\n");

    printf("|      Greetings, traveler! I am the fortune teller. |\n");
    printf("|      I will use my mystic powers to reveal your future. |\n");
    printf("-------------------------------------------------------\n\n");

    randNum = rand() % (MAX_FORTUNES - MIN_FORTUNES + 1) + MIN_FORTUNES; // Generate a random number between MIN_FORTUNES and MAX_FORTUNES

    printf("|      Ponder upon these words of wisdom... |\n");
    printf("---------------------------------------------\n\n");

    for (i = 0; i < randNum; i++) {
        printf("|       %s |\n", fortunes[i % MAX_FORTUNES]); // Print a random fortune from the array
    }

    printf("\n|       Your fortune has been revealed! |\n");
    printf("-------------------------------------------\n\n");

    printf("|       Fare thee well, traveler! May your journey be filled with happiness and success. |\n");
    printf("-----------------------------------------------------------------------------------------\n");

    return 0;
}