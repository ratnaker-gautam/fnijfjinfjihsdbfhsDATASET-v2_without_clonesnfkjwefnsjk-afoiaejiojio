//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12 // Set the desired length of the password
#define NUM_PASSWORDS 5    // The number of passwords to generate
#define MAX_CHARSET 256    // Maximum number of different characters used

// Function to generate a password
void generate_password(char *password) {
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *special_characters = "!@#$%^&*()-_=+[]{};:,.<>?";
    
    char charset[MAX_CHARSET];
    int i, total_length = 0;

    // Concatenate all character sets
    strcpy(charset + total_length, lowercase);
    total_length += strlen(lowercase);
    strcpy(charset + total_length, uppercase);
    total_length += strlen(uppercase);
    strcpy(charset + total_length, digits);
    total_length += strlen(digits);
    strcpy(charset + total_length, special_characters);
    
    // Set random seed
    srand((unsigned int) time(NULL));

    // Generate password
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % total_length];
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password
}

// Function to check if a password is secure
int is_password_secure(const char *password) {
    int has_lowercase = 0, has_uppercase = 0, has_digit = 0, has_special = 0;
    
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (islower(password[i])) has_lowercase = 1;
        else if (isupper(password[i])) has_uppercase = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (strchr("!@#$%^&*()-_=+[]{};:,.<>?", password[i])) has_special = 1;

        // Short-circuit if all conditions are met
        if (has_lowercase && has_uppercase && has_digit && has_special) break;
    }

    return has_lowercase && has_uppercase && has_digit && has_special;
}

// Function to print a shared header for all passwords
void print_header(void) {
    printf("------------------------------------\n");
    printf("         Generated Passwords        \n");
    printf("------------------------------------\n");
}

// Function to generate multiple secure passwords
void generate_multiple_passwords(int num_passwords) {
    char password[PASSWORD_LENGTH + 1];
    int count = 0;

    print_header();

    while (count < num_passwords) {
        generate_password(password);
        
        if (is_password_secure(password)) {
            printf("Password %d: %s\n", count + 1, password);
            count++;
        }
    }
    
    printf("------------------------------------\n");
}

// Main function
int main() {
    printf("Welcome to the Secure Password Generator!\n");
    generate_multiple_passwords(NUM_PASSWORDS);
    
    return 0;
}