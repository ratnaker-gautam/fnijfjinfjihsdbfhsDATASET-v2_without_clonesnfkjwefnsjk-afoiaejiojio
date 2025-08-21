//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 10
#define MAX_TRIES 10

// Function to generate a random character
char getRandomCharacter(char *charset, int setSize) {
    return charset[rand() % setSize];
}

// Function to generate a secure password
void generatePassword(char *password, int length) {
    char lower[] = "abcdefghijklmnopqrstuvwxyz";
    char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char digits[] = "0123456789";
    char symbols[] = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    
    const char *charSet[] = {lower, upper, digits, symbols};
    int charSetSizes[] = {strlen(lower), strlen(upper), strlen(digits), strlen(symbols)};
    
    // Ensure the password contains at least one of each character type
    password[0] = getRandomCharacter(lower, charSetSizes[0]);
    password[1] = getRandomCharacter(upper, charSetSizes[1]);
    password[2] = getRandomCharacter(digits, charSetSizes[2]);
    password[3] = getRandomCharacter(symbols, charSetSizes[3]);

    // Fill the remaining characters randomly
    for (int i = 4; i < length; i++) {
        int randomCharSet = rand() % 4;
        password[i] = getRandomCharacter(charSet[randomCharSet], charSetSizes[randomCharSet]);
    }

    // Shuffle the password to make it more random
    for (int i = 0; i < length; i++) {
        int j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null-terminate the string
    password[length] = '\0';
}

// Main function to generate multiple passwords
int main() {
    srand(time(NULL));   // Seed the random number generator

    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // 10 passwords of length 12
    int tries = 0;

    printf("Welcome to the Secure Password Generator!\n");
    printf("Generating %d secure passwords...\n\n", NUM_PASSWORDS);

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generatePassword(passwords[i], PASSWORD_LENGTH);
        printf("Password %d: %s\n", i + 1, passwords[i]);
        
        // Limiting the number of tries
        tries++;
        if (tries >= MAX_TRIES) {
            printf("\nMaximum attempts reached. Exiting...\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("\nAll passwords generated successfully!\n");
    return 0;
}