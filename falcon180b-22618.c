//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the maximum length of a fortune
#define MAX_FORTUNE_LENGTH 80

// Define the number of fortunes
#define NUM_FORTUNES 50

// Function prototypes
void generate_fortunes(char fortunes[][MAX_FORTUNE_LENGTH]);
void print_fortune(char fortune[]);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the fortunes array
    char fortunes[NUM_FORTUNES][MAX_FORTUNE_LENGTH];
    generate_fortunes(fortunes);

    // Print a random fortune
    int index = rand() % NUM_FORTUNES;
    printf("Your fortune: ");
    print_fortune(fortunes[index]);

    return 0;
}

// Generate random fortunes
void generate_fortunes(char fortunes[][MAX_FORTUNE_LENGTH]) {
    // Initialize the fortunes array with empty strings
    for (int i = 0; i < NUM_FORTUNES; i++) {
        strcpy(fortunes[i], "");
    }

    // Add some example fortunes
    strcpy(fortunes[0], "You will find great success in your endeavors.");
    strcpy(fortunes[1], "A pleasant surprise awaits you today.");
    strcpy(fortunes[2], "Your hard work will pay off soon.");
    strcpy(fortunes[3], "You are destined for greatness.");
    strcpy(fortunes[4], "A new opportunity is coming your way.");

    // Add some more fortunes
    for (int i = 5; i < NUM_FORTUNES; i++) {
        char fortune[MAX_FORTUNE_LENGTH];
        sprintf(fortune, "Fortune #%d", i);
        strcpy(fortunes[i], fortune);
    }
}

// Print a fortune
void print_fortune(char fortune[]) {
    printf("%s\n", fortune);
}