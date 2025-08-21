//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function declarations
void displayWelcomeMessage();
void getUserInput(char *name);
void generateFortune();
void displayFortune(const char *fortune);

int main() {
    char name[50];

    displayWelcomeMessage();
    getUserInput(name);
    generateFortune();

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("This is a mystical journey into your future.\n\n");
}

// Function to get user's name
void getUserInput(char *name) {
    printf("Please enter your name: ");
    fgets(name, 50, stdin);
    // Remove newline character if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
}

// Function to generate and display a random fortune
void generateFortune() {
    // Seed the random number generator
    srand(time(NULL));

    // Fortune options
    const char *fortunes[] = {
        "You will find great success in your endeavors.",
        "A shadow of doubt may linger, trust your intuition.",
        "Adventure awaits you, prepare for surprises.",
        "An unexpected challenge will turn into a great opportunity.",
        "Love is closer than you think; keep your heart open.",
        "A chance meeting will bring about great fortune.",
        "The stars are aligned; today is your lucky day!",
        "Your creativity will shine, pursue your artistic side.",
        "A friend will need your support; be there for them.",
        "Wealth is in your future, but it may not be monetary."
    };

    // Randomly select a fortune
    int index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
    displayFortune(fortunes[index]);
}

// Function to display the fortune to the user
void displayFortune(const char *fortune) {
    printf("\nYour fortune is:\n");
    printf("%s\n", fortune);
    printf("\nMay the universe guide you!\n");
}