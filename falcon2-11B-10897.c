//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int checkPasswordStrength(const char* password) {
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int length = strlen(password);
    int i;

    // Check for length
    if (length < 8) {
        return 0;
    }

    // Check for uppercase letter
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase++;
        }
    }

    // Check for lowercase letter
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase++;
        }
    }

    // Check for digit
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit++;
        }
    }

    // Check for special character
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special++;
        }
    }

    // Check for at least one of each
    if (uppercase < 1 || lowercase < 1 || digit < 1 || special < 1) {
        return 0;
    }

    return 1;
}

int main() {
    const char* password1 = "P@ssw0rd";
    const char* password2 = "P@ssw0rd!";
    const char* password3 = "password123";
    const char* password4 = "p@ssw0rd!";
    const char* password5 = "abc123";
    const char* password6 = "password";

    printf("Password 1: %s - %s\n", password1, checkPasswordStrength(password1)? "Strong" : "Weak");
    printf("Password 2: %s - %s\n", password2, checkPasswordStrength(password2)? "Strong" : "Weak");
    printf("Password 3: %s - %s\n", password3, checkPasswordStrength(password3)? "Strong" : "Weak");
    printf("Password 4: %s - %s\n", password4, checkPasswordStrength(password4)? "Strong" : "Weak");
    printf("Password 5: %s - %s\n", password5, checkPasswordStrength(password5)? "Strong" : "Weak");
    printf("Password 6: %s - %s\n", password6, checkPasswordStrength(password6)? "Strong" : "Weak");

    return 0;
}