//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define LOWERCASE_LETTERS "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE_LETTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()-_=+[]{};:,.<>?/"

void generateSecurePassword(char *password) {
    int i, charType;
    int lowerLen = strlen(LOWERCASE_LETTERS);
    int upperLen = strlen(UPPERCASE_LETTERS);
    int digitLen = strlen(DIGITS);
    int specialLen = strlen(SPECIAL_CHARACTERS);
    
    // Ensure the password contains at least one of each type of character
    password[0] = LOWERCASE_LETTERS[rand() % lowerLen];
    password[1] = UPPERCASE_LETTERS[rand() % upperLen];
    password[2] = DIGITS[rand() % digitLen];
    password[3] = SPECIAL_CHARACTERS[rand() % specialLen];

    // Fill the rest of the password randomly
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        charType = rand() % 4; // Choose random character type
        switch (charType) {
            case 0:
                password[i] = LOWERCASE_LETTERS[rand() % lowerLen];
                break;
            case 1:
                password[i] = UPPERCASE_LETTERS[rand() % upperLen];
                break;
            case 2:
                password[i] = DIGITS[rand() % digitLen];
                break;
            case 3:
                password[i] = SPECIAL_CHARACTERS[rand() % specialLen];
                break;
        }
    }

    // Shuffle the password to ensure randomness
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int randIndex = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[randIndex];
        password[randIndex] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator

    printf("Generating a secure password...\n");
    generateSecurePassword(password);
    printf("Generated Password: %s\n", password);

    return 0;
}