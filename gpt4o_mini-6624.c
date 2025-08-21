//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *lowercase_letters = "abcdefghijklmnopqrstuvwxyz";
const char *uppercase_letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *numbers = "0123456789";
const char *special_characters = "!@#$%^&*()-=_+[]{}|;:,.<>?";

void generate_password(char *password) {
    int i, random_index;
    int total_chars = strlen(lowercase_letters) + strlen(uppercase_letters) + 
                     strlen(numbers) + strlen(special_characters);
    
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    for(i = 0; i < PASSWORD_LENGTH; i++) {
        random_index = rand() % total_chars;
        if (random_index < strlen(lowercase_letters)) {
            password[i] = lowercase_letters[random_index];
        } else if (random_index < strlen(lowercase_letters) + strlen(uppercase_letters)) {
            password[i] = uppercase_letters[random_index - strlen(lowercase_letters)];
        } else if (random_index < strlen(lowercase_letters) + strlen(uppercase_letters) + strlen(numbers)) {
            password[i] = numbers[random_index - (strlen(lowercase_letters) + strlen(uppercase_letters))];
        } else {
            password[i] = special_characters[random_index - (strlen(lowercase_letters) + strlen(uppercase_letters) + strlen(numbers))];
        }
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null-terminating the string
}

void print_passwords() {
    char password[PASSWORD_LENGTH + 1]; // +1 for null character
    printf("Generated Passwords:\n");
    
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(password);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    printf("Welcome to the C Secure Password Generator!\n");
    printf("Generating %d secure passwords of length %d...\n", NUM_PASSWORDS, PASSWORD_LENGTH);
    
    print_passwords();
    
    printf("Enjoy your secure passwords! Stay safe.\n");
    return 0;
}