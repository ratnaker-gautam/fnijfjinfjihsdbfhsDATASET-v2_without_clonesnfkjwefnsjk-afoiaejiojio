//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define LOWERCASE_CHARS "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGIT_CHARS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()_-+=<>?{}[]~"
#define TOTAL_CHARS (sizeof(LOWERCASE_CHARS) - 1 + sizeof(UPPERCASE_CHARS) - 1 + sizeof(DIGIT_CHARS) - 1 + sizeof(SPECIAL_CHARS) - 1)

void generate_password(char *password);
void ensure_criteria(char *password);
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]);
int is_secure(char *password);

int main() {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];
    srand(time(NULL));
    
    // Generate passwords.
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
        ensure_criteria(passwords[i]);

        // Check if the generated password meets the security criteria.
        while (!is_secure(passwords[i])) {
            generate_password(passwords[i]);
            ensure_criteria(passwords[i]);
        }
    }
    
    // Print the generated passwords.
    print_passwords(passwords);
    
    return 0;
}

// Function to generate a random password
void generate_password(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int rand_index = rand() % TOTAL_CHARS;
        // Choose the character based on the random index
        if (rand_index < strlen(LOWERCASE_CHARS)) {
            password[i] = LOWERCASE_CHARS[rand_index];
        } else if (rand_index < strlen(LOWERCASE_CHARS) + strlen(UPPERCASE_CHARS)) {
            password[i] = UPPERCASE_CHARS[rand_index - strlen(LOWERCASE_CHARS)];
        } else if (rand_index < strlen(LOWERCASE_CHARS) + strlen(UPPERCASE_CHARS) + strlen(DIGIT_CHARS)) {
            password[i] = DIGIT_CHARS[rand_index - (strlen(LOWERCASE_CHARS) + strlen(UPPERCASE_CHARS))];
        } else {
            password[i] = SPECIAL_CHARS[rand_index - (strlen(LOWERCASE_CHARS) + strlen(UPPERCASE_CHARS) + strlen(DIGIT_CHARS))];
        }
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

// Function to ensure that the password includes at least one of each type of character
void ensure_criteria(char *password) {
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (islower(password[i])) has_lower = 1;
        else if (isupper(password[i])) has_upper = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(SPECIAL_CHARS, password[i])) has_special = 1;
    }
    
    // If any criteria is not met, regenerate password
    if (!has_lower || !has_upper || !has_digit || !has_special) {
        generate_password(password);
        ensure_criteria(password);
    }
}

// Function to print the passwords
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}

// Check if the password is secure according to defined criteria
int is_secure(char *password) {
    if (strlen(password) < PASSWORD_LENGTH) return 0;
    
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (islower(password[i])) has_lower = 1;
        else if (isupper(password[i])) has_upper = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr(SPECIAL_CHARS, password[i])) has_special = 1;
    }
    
    return has_lower && has_upper && has_digit && has_special;
}