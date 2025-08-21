//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of the password
const char* password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Check for various character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        if (islower(password[i])) has_lower = 1;
        if (isdigit(password[i])) has_digit = 1;
        if (ispunct(password[i])) has_special = 1;
    }

    // Determine strength based on criteria met
    if (length >= 8 && has_upper && has_lower && has_digit && has_special) {
        return "Strong! 🎉 Your password is SUPER secure!";
    } else if (length >= 6 && ((has_upper && has_lower && has_digit) || (has_lower && has_special) || (has_upper && has_special))) {
        return "Moderate! 😊 Your password is decent, but it could use some improvement.";
    } else {
        return "Weak! 😟 Your password needs more love! Try adding a mix of characters.";
    }
}

// Function to clear the input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    char password[100];

    // Greet the user
    printf("\033[1;32m");
    printf("Welcome to the Fantastic Password Strength Checker! 🥳\n");
    printf("Your password is your gateway to happiness and security.\n");
    printf("Let's see how strong it is!\n\033[0m");

    // Prompt the user for a password
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Call the strength checking function
    const char* strength = password_strength(password);

    // Display the result
    printf("\033[1;34m");
    printf("Password: \"%s\"\n", password);
    printf("Strength Assessment: %s\n", strength);
    printf("\033[0m");

    // Encouraging closing message
    printf("\033[1;35m");
    printf("Remember! A strong password is like a good umbrella; it protects you from the rain! ☂️\n");
    printf("\033[0m");

    return 0;
}