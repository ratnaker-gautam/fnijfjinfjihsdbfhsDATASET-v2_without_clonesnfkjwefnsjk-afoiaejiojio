//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
const char* check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_characters = "!@#$%^&*()-_+=~`[]{}|;:'\",.<>?/";

    if (length < 8) {
        return "Weak: Password must be at least 8 characters long";
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i]))
            has_upper = 1;
        else if (islower(password[i]))
            has_lower = 1;
        else if (isdigit(password[i]))
            has_digit = 1;
        else if (strchr(special_characters, password[i]))
            has_special = 1;
    }

    if (has_upper && has_lower && has_digit && has_special) {
        return "Strong: Password meets all criteria";
    } else if ((has_upper + has_lower + has_digit + has_special) >= 3) {
        return "Medium: Password could be improved";
    } else {
        return "Weak: Password should include upper, lower, digit, and special characters";
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    if (fgets(password, MAX_PASSWORD_LENGTH, stdin) != NULL) {
        // Remove newline character from the input
        password[strcspn(password, "\n")] = 0;

        const char *strength = check_password_strength(password);
        printf("%s\n", strength);
    } else {
        printf("Error reading password input!\n");
    }

    return 0;
}