//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function prototypes
void generatePassword(char* password, int length);
int isValidPassword(const char* password);
void printPassword(const char* password);
void generateSecurePasswords(int numPasswords, int length);

int main() {
    srand(time(NULL)); // Initialize random number generator

    printf("Secure Password Generator\n");
    printf("=========================\n");

    generateSecurePasswords(NUM_PASSWORDS, PASSWORD_LENGTH);

    return 0;
}

// Function to generate a secure password
void generatePassword(char* password, int length) {
    const char* lower = "abcdefghijklmnopqrstuvwxyz";
    const char* upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char* digits = "0123456789";
    const char* symbols = "!@#$%^&*()-_=+[]{}|;:,.<>?";

    // Ensure the password contains at least one character from each category
    password[0] = lower[rand() % strlen(lower)];
    password[1] = upper[rand() % strlen(upper)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = symbols[rand() % strlen(symbols)];

    // Fill in the rest of the password with random characters from all categories
    const char* combined = lower;
    combined = strcat(strdup(combined), upper);
    combined = strcat(strdup(combined), digits);
    combined = strcat(strdup(combined), symbols);

    for (int i = 4; i < length; i++) {
        password[i] = combined[rand() % strlen(combined)];
    }

    // Shuffle the password to avoid predictable order
    for (int i = 0; i < length; i++) {
        int randIndex = rand() % length;
        char temp = password[i];
        password[i] = password[randIndex];
        password[randIndex] = temp;
    }

    password[length] = '\0'; // Null-terminate the string
}

// Function to validate the password
int isValidPassword(const char* password) {
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSymbol = 0;
    const char* symbols = "!@#$%^&*()-_=+[]{}|;:,.<>?";

    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') hasLower = 1;
        if (password[i] >= 'A' && password[i] <= 'Z') hasUpper = 1;
        if (password[i] >= '0' && password[i] <= '9') hasDigit = 1;
        if (strchr(symbols, password[i])) hasSymbol = 1;
    }

    return hasLower && hasUpper && hasDigit && hasSymbol;
}

// Function to print the password if valid
void printPassword(const char* password) {
    if (isValidPassword(password)) {
        printf("Generated Password: %s\n", password);
    } else {
        printf("Generated Password is not secure enough.\n");
    }
}

// Function to generate multiple secure passwords
void generateSecurePasswords(int numPasswords, int length) {
    for (int i = 0; i < numPasswords; i++) {
        char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
        generatePassword(password, length);
        printPassword(password);
    }
}