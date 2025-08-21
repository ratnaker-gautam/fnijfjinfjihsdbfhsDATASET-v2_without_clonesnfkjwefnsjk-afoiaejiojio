//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void display_intro() {
    printf("====================================\n");
    printf("       Brave Fortune Teller        \n");
    printf("====================================\n");
    printf("Ask your question and find your destiny!\n");
    printf("Press enter to receive your fortune...\n");
}

void generate_fortune(char *fortune) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will discover a hidden talent.",
        "A great opportunity lies ahead.",
        "Beware of unexpected alliances.",
        "A friend will bring good news.",
        "Past actions will have positive effects.",
        "Your creativity will thrive soon.",
        "An adventure is on the horizon.",
        "Unexpected wealth is coming your way.",
        "A choice you make today will change your life.",
        "Happiness will emerge from a surprising place."
    };

    // Seed the random number generator
    srand(time(NULL));
    // Generate a random index
    int index = rand() % MAX_FORTUNES;
    // Copy the fortune to the provided string
    strncpy(fortune, fortunes[index], MAX_LENGTH - 1);
    fortune[MAX_LENGTH - 1] = '\0'; // Ensure null-termination
}

void display_fortune(const char *fortune) {
    printf("Your Fortune: %s\n", fortune);
}

int main() {
    char fortune[MAX_LENGTH];

    // Display introductory message
    display_intro();
    
    // Wait for user to press enter
    getchar();

    // Generate and display the fortune
    generate_fortune(fortune);
    display_fortune(fortune);
    
    printf("====================================\n");
    printf("         Thank you for visiting!    \n");
    printf("====================================\n");

    return 0;
}