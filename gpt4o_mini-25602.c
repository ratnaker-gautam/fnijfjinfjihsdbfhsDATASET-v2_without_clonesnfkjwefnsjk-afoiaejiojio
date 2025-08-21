//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function declarations
void display_intro();
void generate_fortune(char fortunes[MAX_FORTUNES][256]);
void get_user_input();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Array to store the fortunes
    char fortunes[MAX_FORTUNES][256] = {
        "You will find great success in your recent endeavors.",
        "Beware of unexpected opportunities; they may not be all they seem.",
        "Love is in the air; prepare yourself for romance!",
        "An exciting event will soon bring new friends into your life.",
        "You will overcome a significant challenge soon.",
        "A financial windfall is on the horizon!",
        "You will travel to a beautiful place in the near future.",
        "Your kindness will lead you to something extraordinary.",
        "Keep your eyes open; destiny is knocking at your door.",
        "An old friend will reconnect with you unexpectedly."
    };

    // Display introduction
    display_intro();

    // Get user input to generate fortune
    get_user_input();

    // Generate and display a fortune
    generate_fortune(fortunes);

    return 0;
}

void display_intro() {
    printf("====================================\n");
    printf("      Welcome to the Fortune Teller\n");
    printf("====================================\n");
    printf("Ask me a question and I will reveal your fortune!\n");
    printf("Press Enter to receive your fortune...\n");
    printf("====================================\n");
}

void generate_fortune(char fortunes[MAX_FORTUNES][256]) {
    // Generate a random index
    int index = rand() % MAX_FORTUNES;
    printf("\nYour fortune is: %s\n", fortunes[index]);
}

void get_user_input() {
    // Wait for the user to press Enter
    getchar();
}