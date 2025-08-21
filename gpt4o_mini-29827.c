//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
void declareLove(int lines);
void romanticGreeting(char *name);
void loveQuote();

// Main function
int main() {
    char name[50];
    int lines;

    // Setting a seed for random number generation
    srand(time(NULL));

    // Welcome message
    printf("Welcome to the Realm of Romantic Code!\n");
    printf("Please enter the name of your beloved: ");
    fgets(name, sizeof(name), stdin);
    // Remove the newline character from the name
    name[strcspn(name, "\n")] = 0;

    // Romantic greetings
    romanticGreeting(name);

    // Number of declarations of love
    lines = rand() % 5 + 3; // Random number between 3 and 7
    declareLove(lines);

    // Love quote
    loveQuote();

    return 0;
}

// Function to declare love a specific number of times
void declareLove(int lines) {
    printf("\nHere are your heartfelt declarations of love:\n");
    for(int i = 0; i < lines; i++) {
        printf("Oh dear, my love for you is like a infinite string, endless and beautiful!\n");
    }
}

// Function to print a romantic greeting
void romanticGreeting(char *name) {
    printf("\nDear %s, under the shimmering stars, your name dances in my heart!\n", name);
    printf("Every moment spent without you feels like an eternity.\n");
    printf("Your laughter is the melody of my soul, and your smile illuminates my darkest days.\n");
}

// Function to print a love quote
void loveQuote() {
    const char *quotes[] = {
        "Love is composed of a single soul inhabiting two bodies.",
        "I have waited for this opportunity for more than half a century, to repeat to you once again my vow of eternal fidelity and everlasting love.",
        "In all the world, there is no heart for me like yours. In all the world, there is no love for you like mine.",
        "You are my sun, my moon, and all my stars.",
        "Love does not dominate; it cultivates."
    };

    int randomQuoteIndex = rand() % (sizeof(quotes) / sizeof(quotes[0]));
    
    printf("\nA love quote for you:\n");
    printf("\"%s\"\n", quotes[randomQuoteIndex]);
    
    printf("May your love bloom like a rose, fragrant and vibrant, till the end of days!\n");
}