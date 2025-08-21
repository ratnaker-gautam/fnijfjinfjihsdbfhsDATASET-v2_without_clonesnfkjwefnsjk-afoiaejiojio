//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define SPECIAL_CHARACTERS "!@#$%^&*()-_=+[]{}|;:',.<>?/`~"
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"

void initialize_password(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = '\0';
    }
}

void generate_password(char *password) {
    int lower_len = strlen(LOWERCASE);
    int upper_len = strlen(UPPERCASE);
    int digit_len = strlen(DIGITS);
    int special_len = strlen(SPECIAL_CHARACTERS);

    // Initialize the random seed
    srand(time(NULL));

    // Ensure the password contains at least one of each character type
    password[0] = LOWERCASE[rand() % lower_len];
    password[1] = UPPERCASE[rand() % upper_len];
    password[2] = DIGITS[rand() % digit_len];
    password[3] = SPECIAL_CHARACTERS[rand() % special_len];

    // Fill the rest of the password with random characters
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int category = rand() % 4;
        if (category == 0) {
            password[i] = LOWERCASE[rand() % lower_len];
        } else if (category == 1) {
            password[i] = UPPERCASE[rand() % upper_len];
        } else if (category == 2) {
            password[i] = DIGITS[rand() % digit_len];
        } else {
            password[i] = SPECIAL_CHARACTERS[rand() % special_len];
        }
    }

    // Shuffle the password to avoid predictable sequences
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null terminate the string
}

int main() {
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator

    printf("Welcome to the Lively Secure Password Generator!\n");
    printf("Generating a secure password for you...\n\n");

    generate_password(password);

    printf("Your newly created secure password is: %s\n", password);
    printf("\nRemember to save it securely. Happy surfing!\n");

    return 0;
}