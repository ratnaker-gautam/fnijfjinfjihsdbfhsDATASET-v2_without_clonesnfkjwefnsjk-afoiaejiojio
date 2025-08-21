//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to check password strength
bool check_password_strength(char *password) {
    // Password must be at least 8 characters long
    if (strlen(password) < 8) {
        return false;
    }
    
    // Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_char_count = 0;
    
    for (int i = 0; password[i]!= '\0'; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
        if (islower(password[i])) {
            lowercase_count++;
        }
        if (isdigit(password[i])) {
            digit_count++;
        }
        if (isalnum(password[i])) {
            special_char_count++;
        }
    }
    
    if (uppercase_count < 1 || lowercase_count < 1 || digit_count < 1 || special_char_count < 1) {
        return false;
    }
    
    // Password must not contain any consecutive repeating characters
    for (int i = 0; i < strlen(password) - 1; i++) {
        if (password[i] == password[i+1]) {
            return false;
        }
    }
    
    return true;
}

int main() {
    char *password = "P@ssw0rd";
    
    if (check_password_strength(password)) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }
    
    return 0;
}