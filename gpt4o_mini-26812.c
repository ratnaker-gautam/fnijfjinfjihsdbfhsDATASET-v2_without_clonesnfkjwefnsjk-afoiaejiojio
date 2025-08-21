//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

// Function prototypes
void display_header();
void display_fortune(const char *fortune);

int main() {
    // Seed random number generator
    srand(time(NULL));

    // List of fortunes
    const char *fortunes[NUM_FORTUNES] = {
        "You will find a great treasure in an unexpected place.",
        "A stranger will bring you good news.",
        "You will soon embark on a new adventure.",
        "Don’t be afraid to take that leap of faith.",
        "A past acquaintance will reappear in your life.",
        "You will encounter a delightful surprise today.",
        "Your efforts will soon bear fruit.",
        "A journey of a thousand miles begins with a single step.",
        "The universe is aligning for you to succeed.",
        "Someone close to you is harboring a secret."
    };

    // Display the program header
    display_header();

    // Generate a random fortune
    int index = rand() % NUM_FORTUNES;
    
    // Display the fortune
    display_fortune(fortunes[index]);

    return 0;
}

// Function to display the header
void display_header() {
    // Retro art style header
    printf("*******************************************\n");
    printf("*                                         *\n");
    printf("*          WELCOME TO THE                 *\n");
    printf("*          AUTOMATED FORTUNE TELLER       *\n");
    printf("*                                         *\n");
    printf("*******************************************\n");
    printf("Press Enter to receive your fortune...\n");
    
    // Wait for user input before showing fortune
    getchar();
}

// Function to display the fortune
void display_fortune(const char *fortune) {
    printf("\nYour Fortune:\n");
    printf("=================================================\n");
    printf("* %s *\n", fortune);
    printf("=================================================\n");
    printf("Thank you for using the Automated Fortune Teller!\n");
    printf("*******************************************\n");
    printf("\nHave a wonderful day!\n");
}