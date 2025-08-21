//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *digits = "0123456789";
const char *specialChars = "!@#$%^&*";

void generateSecurePassword(char *password) {
    int i;
    int lowerLen = strlen(lowercase);
    int upperLen = strlen(uppercase);
    int digitLen = strlen(digits);
    int specialLen = strlen(specialChars);
    
    // Ensure the password has at least one character from each category
    password[0] = lowercase[rand() % lowerLen];
    password[1] = uppercase[rand() % upperLen];
    password[2] = digits[rand() % digitLen];
    password[3] = specialChars[rand() % specialLen];

    // Fill the rest of the password with random characters from all categories
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        int category = rand() % 4;
        switch (category) {
            case 0:
                password[i] = lowercase[rand() % lowerLen];
                break;
            case 1:
                password[i] = uppercase[rand() % upperLen];
                break;
            case 2:
                password[i] = digits[rand() % digitLen];
                break;
            case 3:
                password[i] = specialChars[rand() % specialLen];
                break;
        }
    }

    // Shuffle the password to ensure random order
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

void printPasswords() {
    char password[PASSWORD_LENGTH + 1];
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generateSecurePassword(password);
        printf("Generated Password %d: %s\n", i + 1, password);
    }
}

int main() {
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Display the program information
    printf("=== Secure Password Generator ===\n");
    printf("Generating %d secure passwords with a length of %d characters.\n\n", NUM_PASSWORDS, PASSWORD_LENGTH);

    // Generate and print passwords
    printPasswords();

    printf("\n=== End of Generated Passwords ===\n");
    return 0;
}