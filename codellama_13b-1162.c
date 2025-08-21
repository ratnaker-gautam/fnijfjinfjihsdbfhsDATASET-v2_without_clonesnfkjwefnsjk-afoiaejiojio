//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
/*
 * Password Strength Checker
 *
 * This program checks the strength of a given password
 * based on its length and the presence of certain
 * characters.
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <string.h>

// Define the password strength levels
#define WEAK 0
#define MEDIUM 1
#define STRONG 2

// Define the minimum password length
#define MIN_PASS_LEN 8

// Define the password character sets
#define LOWER_CASE "abcdefghijklmnopqrstuvwxyz"
#define UPPER_CASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DIGITS "0123456789"
#define SYMBOLS "!@#$%^&*()_+-=[]{}|;':\"<>,./?"

// Function to check the password strength
int check_password(char *password) {
    // Check the length of the password
    if (strlen(password) < MIN_PASS_LEN) {
        return WEAK;
    }

    // Check for the presence of certain characters
    int has_lower_case = 0, has_upper_case = 0, has_digits = 0, has_symbols = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(LOWER_CASE, password[i])) {
            has_lower_case = 1;
        } else if (strchr(UPPER_CASE, password[i])) {
            has_upper_case = 1;
        } else if (strchr(DIGITS, password[i])) {
            has_digits = 1;
        } else if (strchr(SYMBOLS, password[i])) {
            has_symbols = 1;
        }
    }

    // Check for the minimum character sets
    if (has_lower_case && has_upper_case && has_digits && has_symbols) {
        return STRONG;
    } else if (has_lower_case && has_upper_case && has_digits) {
        return MEDIUM;
    } else {
        return WEAK;
    }
}

int main() {
    // Get the password from the user
    char password[20];
    printf("Enter your password: ");
    fgets(password, 20, stdin);

    // Check the password strength
    int strength = check_password(password);

    // Print the password strength
    if (strength == WEAK) {
        printf("Weak password\n");
    } else if (strength == MEDIUM) {
        printf("Medium password\n");
    } else if (strength == STRONG) {
        printf("Strong password\n");
    }

    return 0;
}