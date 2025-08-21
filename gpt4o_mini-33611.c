//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUMBER_OF_PASSWORDS 5

// Function to generate a random character from a given set of characters
char getRandomCharacter(const char *set, int length) {
    return set[rand() % length];
}

// Function to generate a secure password
void generateSecurePassword(char *password, int length) {
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *specialChars = "!@#$%^&*()-_=+[]{};:,.<>?";
    
    // Ensure at least one character of each type is in the password
    password[0] = getRandomCharacter(lowercase, strlen(lowercase));
    password[1] = getRandomCharacter(uppercase, strlen(uppercase));
    password[2] = getRandomCharacter(digits, strlen(digits));
    password[3] = getRandomCharacter(specialChars, strlen(specialChars));

    // Fill the rest of the password with random characters from all sets
    const char *allCharacters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{};:,.<>?";
    
    for (int i = 4; i < length; ++i) {
        password[i] = getRandomCharacter(allCharacters, strlen(allCharacters));
    }

    // Shuffle the password to ensure randomness of character positions
    for (int i = 0; i < length; ++i) {
        int randomIndex = rand() % length;
        char temp = password[i];
        password[i] = password[randomIndex];
        password[randomIndex] = temp;
    }

    // Null-terminate the string
    password[length] = '\0';
}

// Function to print the generated passwords
void printPasswords(int numberOfPasswords) {
    char password[PASSWORD_LENGTH + 1];
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < numberOfPasswords; ++i) {
        generateSecurePassword(password, PASSWORD_LENGTH);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Print out generated passwords
    printPasswords(NUMBER_OF_PASSWORDS);

    return 0;
}