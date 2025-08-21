//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASS_LEN 12 // Desired length for the password
#define NUM_SYMBOLS 10

// Function declarations
void generatePassword(char *password, int length);
void mixCharacters(char *password);
int isSecure(char *password);

int main() {
    srand(time(NULL)); // Seed for random number generation
    char password[PASS_LEN + 1]; // +1 for the null terminator
    char choice;

    printf("Welcome to the Secure Password Generator! 🎉\n");
    printf("Ready to create a password? Let's do this! 🤖\n");

    do {
        generatePassword(password, PASS_LEN);
        printf("Generated Password: %s\n", password);

        // Check if the password is secure
        if (isSecure(password)) {
            printf("✅ This password is secure!\n");
        } else {
            printf("⚠️ This password is not secure enough! Let's try again! ⚡\n");
        }

        printf("Do you want to generate another password? (y/n): ");
        while ((choice = getchar()) != '\n' && choice != EOF); // clear input buffer
        choice = getchar();
        while (getchar() != '\n'); // clear input buffer again

    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Secure Password Generator! 🛡️\n");
    return 0;
}

// Function to generate a random password
void generatePassword(char *password, int length) {
    char characters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()";
    for (int i = 0; i < length; i++) {
        password[i] = characters[rand() % (sizeof(characters) - 1)];
    }
    password[length] = '\0'; // Null-terminate the string
    mixCharacters(password); // Shuffle the characters
}

// Function to mix the characters of the password
void mixCharacters(char *password) {
    int n = strlen(password);
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

// Function to check if the password is secure
int isSecure(char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSymbol = 0;
    char symbols[NUM_SYMBOLS] = "!@#$%^&*()";

    for (int i = 0; i < PASS_LEN; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') hasUpper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z') hasLower = 1;
        else if (password[i] >= '0' && password[i] <= '9') hasDigit = 1;
        else if (strchr(symbols, password[i])) hasSymbol = 1;
    }
    return hasUpper && hasLower && hasDigit && hasSymbol;
}