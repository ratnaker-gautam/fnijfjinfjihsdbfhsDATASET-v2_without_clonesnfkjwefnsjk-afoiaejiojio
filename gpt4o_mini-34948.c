//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
const char *check_password_strength(const char *password) {
    int length = strlen(password);
    
    // Initialize strength criteria
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else has_special = 1; // Any non-alphanumeric character is considered special
    }

    // Determine the strength of the password
    if (length >= 12 && has_upper && has_lower && has_digit && has_special) {
        return "💪 Strong password!";
    } else if (length >= 8 && ((has_upper && has_lower) || (has_upper && has_digit) || (has_lower && has_digit))) {
        return "😊 Medium password!";
    } else {
        return "🚫 Weak password!";
    }
}

// Function to get password input from the user
void get_password_input(char *password, int max_length) {
    printf("Please enter your password: ");
    fgets(password, max_length, stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

int main() {
    char password[100];

    printf("🎉 Welcome to Password Strength Checker! 🎉\n");
    printf("Let's help you create a stronger password!\n");

    get_password_input(password, sizeof(password));
    
    // Check password strength
    const char *strength = check_password_strength(password);

    // Display the result
    printf("Your password: \"%s\"\n", password);
    printf("Strength: %s\n", strength);

    printf("Thank you for using the Password Strength Checker! Remember, strong passwords keep you safe! 🛡️\n");
    
    return 0;
}