//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function prototypes
void generate_password(char *password);
void shuffle(char *array, int n);
int is_strong_password(const char *password);

const char *upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower_case = "abcdefghijklmnopqrstuvwxyz";
const char *numbers = "0123456789";
const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";

int main() {
    srand(time(NULL)); // Seed the random number generator

    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Each password + null terminator
    printf("Welcome to the Enchanted Password Generator!\n");
    printf("Generating %d Secure Passwords...\n\n", NUM_PASSWORDS);

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
        // Ensure it's a strong password
        while (!is_strong_password(passwords[i])) {
            generate_password(passwords[i]);
        }
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }

    printf("\nMay your passwords bring you the security and strength of a thousand knights!\n");
    return 0;
}

// Function to generate a random password
void generate_password(char *password) {
    int i = 0;

    // Ensure at least one character from each category
    password[i++] = upper_case[rand() % strlen(upper_case)];
    password[i++] = lower_case[rand() % strlen(lower_case)];
    password[i++] = numbers[rand() % strlen(numbers)];
    password[i++] = special_chars[rand() % strlen(special_chars)];

    // Fill the rest of the password length with random characters
    const char *all_chars = upper_case;
    all_chars = strcat(strdup(all_chars), lower_case);
    all_chars = strcat(strdup(all_chars), numbers);
    all_chars = strcat(strdup(all_chars), special_chars);

    while (i < PASSWORD_LENGTH) {
        password[i++] = all_chars[rand() % strlen(all_chars)];
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string

    // Shuffle the password to randomize the order of characters
    shuffle(password, PASSWORD_LENGTH);
}

// Function to shuffle the characters in a string
void shuffle(char *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Function to check if the password is strong
int is_strong_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') has_upper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z') has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(special_chars, password[i])) has_special = 1;
    }

    return has_upper && has_lower && has_digit && has_special;
}