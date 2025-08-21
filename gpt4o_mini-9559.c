//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

void displayWelcomeMessage() {
    printf("******************************************\n");
    printf("**      Welcome to the Fortune Teller! **\n");
    printf("******************************************\n");
    printf("Prepare to unveil the mysteries of your future...\n\n");
}

void getUserName(char* name) {
    printf("What is your name, seeker of truth? ");
    fgets(name, 100, stdin);
    // Remove newline character if present
    name[strcspn(name, "\n")] = 0; 
}

void askForConfirmation() {
    printf("\nAre you ready to receive your fortune? (yes/no): ");
}

int getRandomFortuneIndex() {
    return rand() % MAX_FORTUNES;
}

void displayFortune(int index) {
    const char* fortunes[MAX_FORTUNES] = {
        "A thrilling time is in your immediate future.",
        "You will find clarity in your confusion.",
        "Expect a surprise encounter soon.",
        "Your creativity will blossom unexpectedly.",
        "A new opportunity will change your life.",
        "Be cautious of new friendships.",
        "An old friend will reach out to you again.",
        "Your hard work will soon pay off.",
        "A significant decision lies ahead.",
        "Do not ignore your instinct; it is guiding you."
    };
    printf("Your fortune: %s\n", fortunes[index]);
}

int main() {
    char userName[100];
    char confirmation[10];
    srand(time(NULL));  // Seed the random number generator

    displayWelcomeMessage();
    getUserName(userName);

    askForConfirmation();
    fgets(confirmation, 10, stdin);
    
    // Remove newline character if present
    confirmation[strcspn(confirmation, "\n")] = 0;

    if (strncmp(confirmation, "yes", 3) == 0) {
        printf("\n%s, your fortune is being calculated...\n", userName);
        int fortuneIndex = getRandomFortuneIndex();
        displayFortune(fortuneIndex);
    } else {
        printf("\nThat's alright, %s. Come back when you're ready for the truth!\n", userName);
    }

    printf("Would you like to ask another question? (yes/no): ");
    fgets(confirmation, 10, stdin);
    confirmation[strcspn(confirmation, "\n")] = 0;

    while (strncmp(confirmation, "yes", 3) == 0) {
        askForConfirmation();
        fgets(confirmation, 10, stdin);
        confirmation[strcspn(confirmation, "\n")] = 0;

        if (strncmp(confirmation, "yes", 3) == 0) {
            printf("\n%s, your fortune is being calculated...\n", userName);
            int fortuneIndex = getRandomFortuneIndex();
            displayFortune(fortuneIndex);
        } else {
            printf("\nNo worries, %s! Remember, the future holds many possibilities!\n", userName);
            break;
        }

        printf("Would you like to ask another question? (yes/no): ");
        fgets(confirmation, 10, stdin);
        confirmation[strcspn(confirmation, "\n")] = 0;
    }

    printf("Thank you for visiting the Fortune Teller, %s! May your path be illuminated.\n", userName);
    return 0;
}