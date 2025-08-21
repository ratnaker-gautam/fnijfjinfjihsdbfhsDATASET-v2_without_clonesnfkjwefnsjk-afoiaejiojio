//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

const char *fortunes[MAX_FORTUNES] = {
    "You will have a great day!",
    "An exciting opportunity lies ahead.",
    "Happiness is around the corner.",
    "Look for inspiration in unexpected places.",
    "Your kindness will be rewarded soon.",
    "A thrilling adventure is coming your way.",
    "Dream big, and the universe will listen.",
    "Trust your instincts; they will guide you.",
    "Great things are on the horizon.",
    "You will soon achieve what you have been working for."
};

void print_intro() {
    printf("Welcome to the C Automated Fortune Teller!\n");
    printf("Ask a question and we will reveal your fortune.\n");
    printf("Press enter to receive your fortune!\n");
}

void print_fortune() {
    int random_index = rand() % MAX_FORTUNES; // Get a random index for the fortune
    printf("Your fortune: %s\n", fortunes[random_index]);
}

int main() {
    char buffer[100];
    
    // Seed the random number generator
    srand(time(NULL));

    print_intro();

    // Wait for user input
    fgets(buffer, sizeof(buffer), stdin);

    // Print the fortune
    print_fortune();

    // Ask if the user wants to continue
    while (1) {
        printf("Would you like to receive another fortune? (y/n): ");
        fgets(buffer, sizeof(buffer), stdin);

        if (buffer[0] == 'y' || buffer[0] == 'Y') {
            print_fortune();
        } else if (buffer[0] == 'n' || buffer[0] == 'N') {
            printf("Thank you for using the C Automated Fortune Teller. Have a wonderful day!\n");
            break;
        } else {
            printf("Invalid input. Please enter 'y' for yes or 'n' for no.\n");
        }
    }

    return 0;
}