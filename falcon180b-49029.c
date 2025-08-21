//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check if a character is a letter or a digit
int is_valid_char(char c) {
    return (isalnum(c));
}

// Function to check if a password is strong enough
int is_strong_password(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;
    
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (!isalnum(c)) {
            has_special_char = 1;
        }
    }
    
    if (length >= 8 && has_uppercase && has_lowercase && has_digit && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int strength;
    
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    strength = is_strong_password(password);
    
    if (strength) {
        printf("Your password is strong enough.\n");
    } else {
        printf("Your password is not strong enough.\n");
    }
    
    return 0;
}