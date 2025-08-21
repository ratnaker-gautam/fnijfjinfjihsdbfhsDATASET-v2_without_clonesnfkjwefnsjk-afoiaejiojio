//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const char *DIGITS = "0123456789";
const char *SPECIAL_CHARACTERS = "!@#$%^&*()-_=+[]{}|;:,.<>?/";

void generate_password(char *password, int length) {
    // Ensure that we incorporate at least one of each character type
    password[0] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[1] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARACTERS[rand() % strlen(SPECIAL_CHARACTERS)];

    // Fill the rest of the password with random characters from all sets
    for (int i = 4; i < length; i++) {
        int category = rand() % 4;
        switch (category) {
            case 0:
                password[i] = UPPERCASE[rand() % strlen(UPPERCASE)];
                break;
            case 1:
                password[i] = LOWERCASE[rand() % strlen(LOWERCASE)];
                break;
            case 2:
                password[i] = DIGITS[rand() % strlen(DIGITS)];
                break;
            case 3:
                password[i] = SPECIAL_CHARACTERS[rand() % strlen(SPECIAL_CHARACTERS)];
                break;
        }
    }

    // Shuffle the password to ensure random distribution of characters
    for (int i = 0; i < length; i++) {
        int j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null-terminate the string
    password[length] = '\0';
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Allocate memory for passwords
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];

    printf("Generating %d secure passwords of length %d:\n", NUM_PASSWORDS, PASSWORD_LENGTH);
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i], PASSWORD_LENGTH);
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }

    return 0;
}