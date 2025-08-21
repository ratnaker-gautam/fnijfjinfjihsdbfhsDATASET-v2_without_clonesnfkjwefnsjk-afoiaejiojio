//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{}|;:,.<>?/~`"

// Function to check the strength of the password
int check_password_strength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Invalid length
    }

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(SPECIAL_CHARS, password[i]) != NULL) {
            has_special = 1;
        }
    }

    return has_upper + has_lower + has_digit + has_special;
}

// Function to generate password strength message
const char* strength_message(int strength) {
    if (strength == 0) {
        return "Password does not meet criteria.";
    } else if (strength < 3) {
        return "Weak password.";
    } else if (strength == 3) {
        return "Moderate password.";
    } else {
        return "Strong password!";
    }
}

// Function to display art
void display_art() {
    printf("   _        _           _    _                     \n");
    printf("  | |      | |         | |  | |                    \n");
    printf("  | |  ___ | | ___  ___| |__| | ___  _ __ ___   ___ \n");
    printf("  | | / _ \\| |/ _ \\/ _ \\  __  |/ _ \\| '_ ` _ \\ / _ \\\n");
    printf("  | || (_) | |  __/  __/ |  | | (_) | | | | | |  __/\n");
    printf("  |_| \\___/|_|\\___|\\___|_|  |_|\\___/|_| |_| |_|\\___|\n");
    printf("                                                    \n");
}

int main() {
    display_art();
    
    char password[100];
    
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);
    
    // Displaying strength message
    printf("%s\n", strength_message(strength));

    return 0;
}