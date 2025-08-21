//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_FORTUNE_LENGTH 256

void display_welcome_message() {
    printf("===================================\n");
    printf("   Welcome to the Automated Fortune Teller\n");
    printf("===================================\n");
    printf("Take a moment to relax, and let the universe share its wisdom with you.\n");
    printf("===================================\n\n");
}

void get_fortunes(char fortunes[MAX_FORTUNES][MAX_FORTUNE_LENGTH]) {
    strcpy(fortunes[0], "You will find great joy in unexpected places.");
    strcpy(fortunes[1], "A new opportunity will arise, seize it!");
    strcpy(fortunes[2], "An old friend will contact you soon.");
    strcpy(fortunes[3], "Changes are coming, embrace them.");
    strcpy(fortunes[4], "You will meet someone special this week.");
    strcpy(fortunes[5], "A challenge will soon present itself; face it with confidence.");
    strcpy(fortunes[6], "Your hard work will pay off in the near future.");
    strcpy(fortunes[7], "Someone is thinking of you right now.");
    strcpy(fortunes[8], "Stay positive; good things are on the horizon.");
    strcpy(fortunes[9], "You will inspire someone with your words.");
}

void display_fortune(char fortunes[MAX_FORTUNES][MAX_FORTUNE_LENGTH]) {
    int random_index = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[random_index]);
}

int main() {
    char fortunes[MAX_FORTUNES][MAX_FORTUNE_LENGTH];
    srand(time(NULL)); // Seed the random number generator

    display_welcome_message(); // Display the welcome message
    get_fortunes(fortunes); // Populate the fortunes

    char choice[5]; // Variable to store user choice
    do {
        display_fortune(fortunes); // Display a fortune

        // Ask the user if they want to hear another fortune
        printf("Would you like to hear another fortune? (yes/no): ");
        scanf("%4s", choice); // Read user input

        // trim buffer for safety
        while (getchar() != '\n');

    } while (strcmp(choice, "yes") == 0 || strcmp(choice, "Yes") == 0);

    printf("Thank you for visiting the Automated Fortune Teller! Goodbye!\n");
    return 0;
}