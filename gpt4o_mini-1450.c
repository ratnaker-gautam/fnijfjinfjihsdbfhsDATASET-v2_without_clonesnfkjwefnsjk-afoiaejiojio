//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MIN_LENGTH 12
#define MAX_LENGTH 20
#define NUM_PASSWORDS 5

// Function prototypes
void generatePassword(char *password, int length);
int isSecurePassword(const char *password, int length);
void printPassword(const char *password);

int main() {
    srand(time(NULL)); // Seed the random number generator

    char password[MAX_LENGTH + 1];
    
    printf("Secure Password Generator\n");
    printf("==========================\n");

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        int length = MIN_LENGTH + rand() % (MAX_LENGTH - MIN_LENGTH + 1);
        generatePassword(password, length);
        
        while (!isSecurePassword(password, length)) {
            generatePassword(password, length);
        }
        
        printPassword(password);
    }

    return 0;
}

// Function to generate a random password
void generatePassword(char *password, int length) {
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *specialChars = "!@#$%^&*()-_=+[]{};:,.<>?";

    const char *allChars = lowercase;
    allChars = strcat(strdup(allChars), uppercase);
    allChars = strcat(strdup(allChars), digits);
    allChars = strcat(strdup(allChars), specialChars);

    for (int i = 0; i < length; i++) {
        password[i] = allChars[rand() % strlen(allChars)];
    }
    password[length] = '\0'; // Null-terminate the string

    free((void*)allChars); // Free the allocated memory
}

// Function to check if the password is secure
int isSecurePassword(const char *password, int length) {
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSpecial = 0;

    for (int i = 0; i < length; i++) {
        if (islower(password[i])) hasLower = 1;
        else if (isupper(password[i])) hasUpper = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (strchr("!@#$%^&*()-_=+[]{};:,.<>?", password[i])) hasSpecial = 1;
    }

    return hasLower && hasUpper && hasDigit && hasSpecial; // Ensure all conditions are met
}

// Function to print the password
void printPassword(const char *password) {
    printf("Generated Password: %s\n", password);
}