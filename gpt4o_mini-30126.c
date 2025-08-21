//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function prototypes
void printInstructions();
void getFortune(char *name, char *fortune);
void displayFortune(char *name, char *fortune);

int main() {
    char name[50];
    char *fortunes[MAX_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "An old friend will bring good news.",
        "A new opportunity is on the horizon.",
        "Today is a good day to start new ventures.",
        "Your life will be filled with joy and laughter.",
        "Wisdom is the reward of experience.",
        "You will make a new friend in the coming days.",
        "Adventure awaits; embrace it with open arms.",
        "Be cautious; a surprise may come your way.",
        "Trust your instincts; they will guide you well."
    };

    srand(time(0));  // Seed the random number generator

    printInstructions();

    // Get user name
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    // Remove newline character from name
    name[strcspn(name, "\n")] = 0;

    // Get a fortune
    char *fortune = fortunes[rand() % MAX_FORTUNES];

    // Display the fortune
    displayFortune(name, fortune);
    
    return 0;
}

// Function to print instructions
void printInstructions() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Let the universe guide you with wisdom and insight.\n");
    printf("Type your name when prompted, and let the magic unfold!\n");
    printf("Press Enter to reveal your fortune...\n");
}

// Function to display the fortune to the user
void displayFortune(char *name, char *fortune) {
    printf("\n%s, your fortune is:\n", name);
    printf("\"%s\"\n", fortune);
    printf("May the stars shine brightly on your path!\n");
}