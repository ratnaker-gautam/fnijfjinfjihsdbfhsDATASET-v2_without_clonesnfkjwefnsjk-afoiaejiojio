//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define LOWERCASE 26
#define UPPERCASE 26
#define DIGITS 10
#define SPECIAL_CHARS 8

const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char digits[] = "0123456789";
const char specialChars[] = "!@#$%^&*";

// Function to generate a secure random password
void generatePassword(char *password) {
    int i;
    int randomIndex;
    int charType; // 0: lowercase, 1: uppercase, 2: digit, 3: special

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        charType = rand() % 4; // Randomly choose character type

        switch (charType) {
            case 0:
                randomIndex = rand() % LOWERCASE;
                password[i] = lowercase[randomIndex];
                break;
            case 1:
                randomIndex = rand() % UPPERCASE;
                password[i] = uppercase[randomIndex];
                break;
            case 2:
                randomIndex = rand() % DIGITS;
                password[i] = digits[randomIndex];
                break;
            case 3:
                randomIndex = rand() % SPECIAL_CHARS;
                password[i] = specialChars[randomIndex];
                break;
        }
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string
}

// Function to generate multiple secure passwords
void generateMultiplePasswords(int numPasswords) {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // +1 for null terminator
    int i;

    for (i = 0; i < numPasswords; i++) {
        generatePassword(passwords[i]);
    }

    printf("Generated Passwords:\n");
    for (i = 0; i < numPasswords; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Secure Password Generator\n");
    printf("==========================\n");

    // Generate the specified number of passwords
    generateMultiplePasswords(NUM_PASSWORDS);

    return 0;
}