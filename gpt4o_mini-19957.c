//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check the strength of the password
const char* check_password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) {
        return "Weak: Password must be at least 8 characters long.";
    }
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    if (!has_upper) {
        return "Weak: Include at least one uppercase letter.";
    }
    if (!has_lower) {
        return "Weak: Include at least one lowercase letter.";
    }
    if (!has_digit) {
        return "Weak: Include at least one digit.";
    }
    if (!has_special) {
        return "Weak: Include at least one special character (e.g., @, #, $, %).";
    }

    return "Strong: Your password is strong. Well done!";
}

// Function to gently guide the user through the password creation process
void prompt_user_for_password() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome, dear user! 🌼\n");
    printf("Let's create a strong password for you, shall we? 🌟\n");
    printf("Your password should be at least 8 characters long and include:\n");
    printf("- Uppercase letters\n");
    printf("- Lowercase letters\n");
    printf("- Digits\n");
    printf("- Special characters (e.g., @, #, $, %)\n\n");

    printf("Please enter your desired password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    const char* strength = check_password_strength(password);
    printf("%s\n", strength);
}

int main() {
    prompt_user_for_password();
    return 0;
}