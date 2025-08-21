//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MIN_LENGTH 12
#define MAX_LENGTH 20
#define NUM_PASSWORDS 5

// Function to generate a random character from given types
char generateRandomChar(int type) {
    if (type == 0) {
        // Lowercase letters
        return 'a' + rand() % 26;
    } else if (type == 1) {
        // Uppercase letters
        return 'A' + rand() % 26;
    } else if (type == 2) {
        // Digits
        return '0' + rand() % 10;
    } else {
        // Special characters
        const char *special = "!@#$%^&*()_+-=[]{}|;:,.<>?";
        return special[rand() % strlen(special)];
    }
}

// Function to ensure password has at least one of each required character type
int isValidPassword(char *password, int length) {
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; i < length; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') hasLower = 1;
        else if (password[i] >= 'A' && password[i] <= 'Z') hasUpper = 1;
        else if (password[i] >= '0' && password[i] <= '9') hasDigit = 1;
        else hasSpecial = 1;
    }

    return hasLower && hasUpper && hasDigit && hasSpecial;
}

// Function to generate a secure password
void generatePassword(char *password, int length) {
    int charTypes[4] = {0, 1, 2, 3}; // 0: lowercase, 1: uppercase, 2: digits, 3: special

    // Ensure one character of each type is included
    password[0] = generateRandomChar(0); // Lowercase
    password[1] = generateRandomChar(1); // Uppercase
    password[2] = generateRandomChar(2); // Digit
    password[3] = generateRandomChar(3); // Special

    // Fill the rest of the password with random characters
    for (int i = 4; i < length; i++) {
        int randomTypeIndex = rand() % 4; // Pick random character type
        password[i] = generateRandomChar(randomTypeIndex);
    }

    // Shuffle the password to ensure random order
    for (int i = 0; i < length; i++) {
        int randomIndex = rand() % length;
        // Swap characters
        char temp = password[i];
        password[i] = password[randomIndex];
        password[randomIndex] = temp;
    }

    password[length] = '\0'; // Null-terminate the string
}

// Main function
int main() {
    srand(time(NULL)); // Seed for randomness

    printf("🎉 Welcome to the Secure Password Generator! 🎉\n");
    printf("Generating %d unique secure passwords...\n", NUM_PASSWORDS);

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Generate a random password length between minimum and maximum
        int length = MIN_LENGTH + rand() % (MAX_LENGTH - MIN_LENGTH + 1);
        char password[length + 1]; // +1 for null terminator

        do {
            generatePassword(password, length);
        } while (!isValidPassword(password, length)); // Regenerate if not valid

        printf("🔐 Password %d: %s\n", i + 1, password);
    }

    printf("✨ Password generation complete! Stay secure! ✨\n");
    return 0;
}