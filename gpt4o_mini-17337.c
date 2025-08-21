//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10

// Function to print the introduction and read user input
void print_intro(char *name) {
    printf("Welcome, %s, to the Automated Fortune Teller!\n", name);
    printf("We'll reveal your fortune based on your zodiac sign.\n");
    printf("Please enter your zodiac sign (Aries, Taurus, Gemini, Cancer, Leo, Virgo, Libra, Scorpio, Sagittarius, Capricorn, Aquarius, Pisces): ");
}

// Function to get the user's zodiac sign
void get_zodiac_sign(char *zodiac) {
    fgets(zodiac, 20, stdin);
    zodiac[strcspn(zodiac, "\n")] = 0; // Remove newline character
}

// Function to display a random fortune
void tell_fortune(const char *zodiac) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find a great opportunity soon.",
        "Expect a surprise from an old friend.",
        "Happiness is around the corner.",
        "A new adventure awaits you.",
        "You will soon discover a hidden talent.",
        "A financial windfall is on its way.",
        "Love is in the air; keep your heart open.",
        "You may face some challenges, but don't lose hope.",
        "Your creativity will lead to success.",
        "A significant change is coming - embrace it!"
    };
    
    // Seed random number generator
    srand(time(NULL));
    int random_index = rand() % MAX_FORTUNES; // Select a fortune at random

    // Display the fortune
    printf("As a %s, your fortune is: %s\n", zodiac, fortunes[random_index]);
}

int main() {
    char name[50];
    char zodiac[20];

    // Ask user for their name
    printf("What is your name? ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    // Display introduction and get zodiac sign
    print_intro(name);
    get_zodiac_sign(zodiac);
    
    // Tell the user's fortune
    tell_fortune(zodiac);
    
    printf("Thank you for visiting the Automated Fortune Teller, %s!\n", name);
    return 0;
}