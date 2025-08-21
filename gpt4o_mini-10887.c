//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *uppercase_letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lowercase_letters = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";
const char *special_characters = "!@#$%^&*()-_=+[]{}|;:,.<>?";
const char *all_characters;

void initialize_all_characters() {
    // Dynamically combine all character sets into one string
    all_characters = malloc(strlen(uppercase_letters) + strlen(lowercase_letters) +
                             strlen(digits) + strlen(special_characters) + 1);
    if (all_characters == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(all_characters, uppercase_letters);
    strcat(all_characters, lowercase_letters);
    strcat(all_characters, digits);
    strcat(all_characters, special_characters);
}

void free_all_characters() {
    free((void*)all_characters);
}

char generate_random_character(const char *characters) {
    return characters[rand() % strlen(characters)];
}

void generate_secure_password(char *password) {
    // Ensure random seed is set using current time
    srand((unsigned int)time(NULL));

    // Guarantee at least one character from each category
    password[0] = generate_random_character(uppercase_letters);
    password[1] = generate_random_character(lowercase_letters);
    password[2] = generate_random_character(digits);
    password[3] = generate_random_character(special_characters);

    // Fill the rest of the password length
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = generate_random_character(all_characters);
    }

    // Shuffle the password for randomness
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int random_index = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[random_index];
        password[random_index] = temp;
    }

    // Null terminate the string
    password[PASSWORD_LENGTH] = '\0';
}

void generate_multiple_passwords() {
    char password[PASSWORD_LENGTH + 1]; // +1 for null terminator
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_secure_password(password);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    // Initialize random character sets
    initialize_all_characters();

    // Generate secure passwords
    generate_multiple_passwords();

    // Clean up dynamic memory
    free_all_characters();
    
    return 0;
}