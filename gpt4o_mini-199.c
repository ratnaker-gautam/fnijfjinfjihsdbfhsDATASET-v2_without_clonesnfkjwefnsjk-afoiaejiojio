//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check the strength of the password
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    if (length < 8) {
        printf("Password is too short. Minimum length is 8 characters.\n");
        return 0; // Weak Password
    }
    
    // Loop through each character and check for criteria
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

    // Check criteria for strong password
    if (has_upper && has_lower && has_digit && has_special) {
        printf("Password is strong.\n");
        return 1; // Strong Password
    } else {
        printf("Password is weak. Ensure it contains:\n");
        if (!has_upper) printf("- At least one uppercase letter\n");
        if (!has_lower) printf("- At least one lowercase letter\n");
        if (!has_digit) printf("- At least one digit\n");
        if (!has_special) printf("- At least one special character\n");
        return 0; // Weak Password
    }
}

// Function to get password input safely
void get_password(char *password) {
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    
    get_password(password); // Get password input from user
    check_password_strength(password); // Check the strength of the password
    
    return 0;
}