//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16
#define NUM_PASSWORDS 10
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIALCHARS "!@#$%^&*()-_=+[]{}|;:,.<>?/~`"

void generatePassword(char *password) {
    const char *charSets[] = {LOWERCASE, UPPERCASE, DIGITS, SPECIALCHARS};
    int charSetSize[] = {26, 26, 10, 30}; // Number of characters in each set
    int totalCharSetSize = 0;
    
    // Calculate the total size
    for (int i = 0; i < 4; i++) {
        totalCharSetSize += charSetSize[i];
    }

    // Seeding the random number generator
    srand(time(NULL));

    // Ensure at least one character from each set
    for (int i = 0; i < 4; i++) {
        int randomIndex = rand() % charSetSize[i];
        password[i] = charSets[i][randomIndex];
    }

    // Fill the remaining password length with random characters
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int randomSetIndex = rand() % 4;
        int randomIndex = rand() % charSetSize[randomSetIndex];
        password[i] = charSets[randomSetIndex][randomIndex];
    }

    // Shuffle the password to ensure randomness
    for (int i = PASSWORD_LENGTH - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null-terminate the password
    password[PASSWORD_LENGTH] = '\0';
}

void printGeneratedPasswords() {
    char password[PASSWORD_LENGTH + 1];
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generatePassword(password);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    printf("Welcome to the Secure Password Generator!\n");
    printGeneratedPasswords();
    printf("Password generation complete. Stay secure!\n");
    return 0;
}