//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 100

void displayGreeting() {
    printf("====================================\n");
    printf("          Automated Fortune         \n");
    printf("               Teller               \n");
    printf("====================================\n");
    printf("Welcome! Ask a question about your future!\n");
    printf("Press [Enter] to receive your fortune...\n");
    getchar();
}

void getRandomFortune(char fortunes[MAX_FORTUNES][MAX_LENGTH], int size) {
    int index = rand() % size;
    printf("Your Fortune for today:\n");
    printf("====================================\n");
    printf("%s\n", fortunes[index]);
    printf("====================================\n");
}

void initializeFortunes(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    strcpy(fortunes[0], "You will find great joy in unexpected places.");
    strcpy(fortunes[1], "A mysterious stranger will bring you good news.");
    strcpy(fortunes[2], "Opportunities will arise, be ready to seize them.");
    strcpy(fortunes[3], "A friend will become more significant in your life.");
    strcpy(fortunes[4], "You will embark on a journey that you will never forget.");
    strcpy(fortunes[5], "Wealth is on the horizon, stay positive.");
    strcpy(fortunes[6], "Someone is thinking about you right now.");
    strcpy(fortunes[7], "Your hard work will soon pay off.");
    strcpy(fortunes[8], "A decision made now will benefit you greatly.");
    strcpy(fortunes[9], "Trust your instincts; they will guide you well.");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char fortunes[MAX_FORTUNES][MAX_LENGTH];

    // Initialize fortunes
    initializeFortunes(fortunes);

    // Show greeting and get user input
    displayGreeting();

    // Generate a random fortune
    getRandomFortune(fortunes, MAX_FORTUNES);

    printf("Thank you for using the Automated Fortune Teller!\n");
    printf("====================================\n");
    printf("Would you like to ask again? (y/n): ");

    char choice;
    while (1) {
        choice = getchar();
        while (getchar() != '\n'); // Clear input buffer
        
        if (choice == 'y' || choice == 'Y') {
            displayGreeting();
            getRandomFortune(fortunes, MAX_FORTUNES);
            printf("Would you like to ask again? (y/n): ");
        } else if (choice == 'n' || choice == 'N') {
            printf("Goodbye! May your future be bright!\n");
            break;
        } else {
            printf("Invalid Input. Please enter 'y' for yes or 'n' for no: ");
        }
    }
    
    return 0;
}