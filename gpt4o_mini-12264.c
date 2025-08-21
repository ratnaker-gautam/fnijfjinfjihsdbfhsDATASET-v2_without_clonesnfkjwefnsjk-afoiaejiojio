//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const char *DIGITS = "0123456789";
const char *SPECIAL_CHARACTERS = "!@#$%^&*()_-+=<>?";

void generate_password(char *password) {
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Ensure the password contains at least one character from each category
    password[0] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[1] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARACTERS[rand() % strlen(SPECIAL_CHARACTERS)];

    // Fill the remaining characters randomly from all categories
    const char *all_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+=<>?";
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % strlen(all_characters)];
    }

    // Shuffle the password to avoid predictable patterns
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null-terminate the string
    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];

    printf("Generated Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
        printf("%d: %s\n", i + 1, passwords[i]);
    }

    // Optionally, store passwords in a file
    FILE *file = fopen("passwords.txt", "w");
    if (file == NULL) {
        perror("Unable to open file");
        return 1;
    }

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        fprintf(file, "%s\n", passwords[i]);
    }
    fclose(file);

    printf("Passwords saved to passwords.txt\n");

    return 0;
}