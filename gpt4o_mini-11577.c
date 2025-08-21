//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{};:,.<>?/|"
#define LOWERCASE_LENGTH (sizeof(LOWERCASE) - 1)
#define UPPERCASE_LENGTH (sizeof(UPPERCASE) - 1)
#define DIGITS_LENGTH (sizeof(DIGITS) - 1)
#define SPECIAL_CHARS_LENGTH (sizeof(SPECIAL_CHARS) - 1)

// Function to check if the password meets criteria
int isValidPassword(char* password) {
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            hasLower = 1;
        } else if (password[i] >= 'A' && password[i] <= 'Z') {
            hasUpper = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            hasDigit = 1;
        } else {
            hasSpecial = 1;
        }
    }

    return hasLower && hasUpper && hasDigit && hasSpecial;
}

// Function to generate a random password
void generatePassword(char* password) {
    const char* charSets[] = {LOWERCASE, UPPERCASE, DIGITS, SPECIAL_CHARS};
    int charSetSizes[] = {
        LOWERCASE_LENGTH,
        UPPERCASE_LENGTH,
        DIGITS_LENGTH,
        SPECIAL_CHARS_LENGTH
    };

    // Ensuring each category is represented in the password
    password[0] = LOWERCASE[rand() % LOWERCASE_LENGTH];
    password[1] = UPPERCASE[rand() % UPPERCASE_LENGTH];
    password[2] = DIGITS[rand() % DIGITS_LENGTH];
    password[3] = SPECIAL_CHARS[rand() % SPECIAL_CHARS_LENGTH];

    // Fill the remaining length of the password randomly
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int charSetIndex = rand() % 4;
        password[i] = charSets[charSetIndex][rand() % charSetSizes[charSetIndex]];
    }

    // Shuffle the password to remove the predictable structure
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

// Function to generate multiple passwords
void generateMultiplePasswords() {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Extra space for null-terminator

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generatePassword(passwords[i]);
        while (!isValidPassword(passwords[i])) {
            generatePassword(passwords[i]); // Regenerate if invalid
        }
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Secure Password Generator\n");
    printf("===========================\n\n");
    generateMultiplePasswords();

    return 0;
}