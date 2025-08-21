//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of fortunes
#define NUM_FORTUNES 50

// Fortune structure
typedef struct {
    char *text;
    int length;
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(Fortune fortune);

int main() {
    // Seed the random number generator
    srand(time(0));

    // Initialize the fortunes array
    Fortune fortunes[NUM_FORTUNES];
    generateFortunes(fortunes);

    // Print a random fortune
    int index = rand() % NUM_FORTUNES;
    printFortune(fortunes[index]);

    return 0;
}

// Generate the fortunes
void generateFortunes(Fortune fortunes[]) {
    fortunes[0].text = "You will meet a tall, dark stranger.";
    fortunes[0].length = strlen(fortunes[0].text);

    fortunes[1].text = "A financial opportunity is coming your way.";
    fortunes[1].length = strlen(fortunes[1].text);

    fortunes[2].text = "You will find love in unexpected places.";
    fortunes[2].length = strlen(fortunes[2].text);

    //...

    fortunes[NUM_FORTUNES - 1].text = "Your future is bright and full of possibilities.";
    fortunes[NUM_FORTUNES - 1].length = strlen(fortunes[NUM_FORTUNES - 1].text);
}

// Print a fortune
void printFortune(Fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}