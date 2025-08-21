//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12      // Length of the generated password
#define CAPITAL_LETTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LOWERCASE_LETTERS "abcdefghijklmnopqrstuvwxyz"
#define DIGITS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()-_=+[]{};:,.<>?/~"

void shuffle(char *array, int n) {
    // Shuffle the given array elements
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void generatePassword(char *password) {
    // Ensure the password contains at least one of each character type
    int index = 0;

    // Add at least one character from each category
    password[index++] = CAPITAL_LETTERS[rand() % strlen(CAPITAL_LETTERS)];
    password[index++] = LOWERCASE_LETTERS[rand() % strlen(LOWERCASE_LETTERS)];
    password[index++] = DIGITS[rand() % strlen(DIGITS)];
    password[index++] = SPECIAL_CHARACTERS[rand() % strlen(SPECIAL_CHARACTERS)];

    // Fill the remaining length with random characters from all categories
    char all_characters[strlen(CAPITAL_LETTERS) + strlen(LOWERCASE_LETTERS) + 
                         strlen(DIGITS) + strlen(SPECIAL_CHARACTERS) + 1];
    strcpy(all_characters, CAPITAL_LETTERS);
    strcat(all_characters, LOWERCASE_LETTERS);
    strcat(all_characters, DIGITS);
    strcat(all_characters, SPECIAL_CHARACTERS);

    for (int i = index; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % strlen(all_characters)];
    }

    // Null-terminate the password string
    password[PASSWORD_LENGTH] = '\0';

    // Shuffle the password to ensure randomness
    shuffle(password, PASSWORD_LENGTH);
}

int main() {
    srand(time(0));  // Seed the random number generator

    char password[PASSWORD_LENGTH + 1];  // +1 for the null-terminator
    generatePassword(password);

    printf("Secure generated password: %s\n", password);
    return 0;
}