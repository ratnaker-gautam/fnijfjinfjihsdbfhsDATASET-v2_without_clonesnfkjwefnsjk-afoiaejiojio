//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_USER_INPUT 100

void display_greeting() {
    printf("========================================\n");
    printf("       Welcome to the Fortune Teller!  \n");
    printf("========================================\n");
    printf("Ask a question in your mind,\n");
    printf("And let the universe guide your path...\n");
    printf("\nPress Enter to reveal your fortune...\n");
    getchar(); // Wait for user to press Enter
}

void get_fortune(char *fortune) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will achieve great success soon.",
        "A thrilling time is in your immediate future.",
        "Your hard work will soon pay off.",
        "An unexpected event will bring you joy.",
        "You will encounter an exciting opportunity.",
        "A friend will become a great ally.",
        "Embrace change; it could lead to happiness.",
        "Your kindness will lead to unexpected rewards.",
        "Look to the stars for guidance.",
        "A surprise will brighten your day."
    };

    int random_index = rand() % MAX_FORTUNES; // Get a random fortune
    strcpy(fortune, fortunes[random_index]); // Copy fortune to provided buffer
}

void follow_up() {
    char response[MAX_USER_INPUT];
    printf("Would you like to ask another question? (yes/no): ");
    fgets(response, sizeof(response), stdin); // Get user response

    // Trim newline character from input
    response[strcspn(response, "\n")] = 0;
    
    if (strcasecmp(response, "yes") == 0) {
        return; // User wants to ask again
    } else if (strcasecmp(response, "no") == 0) {
        printf("Thank you for visiting the Fortune Teller. Have a wonderful day!\n");
        exit(0); // Exit the program
    } else {
        printf("I didn't understand that. Let's proceed with a fortune anyway.\n");
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    char fortune[256];

    while (1) {
        display_greeting(); // Display initial greeting
        get_fortune(fortune); // Get a random fortune
        printf("Your fortune: %s\n", fortune); // Display the fortune
        follow_up(); // Ask the user if they want another fortune
    }

    return 0; // Program should never reach here
}