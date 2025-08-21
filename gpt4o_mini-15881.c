//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 128

int is_strong_password(const char *password) {
    int length = strlen(password);
    if (length < 8) {
        return 0; // Too short
    }

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    // At least one of each character type is required
    if (has_upper && has_lower && has_digit && has_special) {
        return 1; // Strong password
    }

    return 0; // Not strong
}

void display_feedback(const char *password) {
    int length = strlen(password);
    
    if (length < 8) {
        printf("Password is too short! Consider using at least 8 characters.\n");
    } else if (length >= 8 && length < 12) {
        printf("Password length is decent, consider making it longer for better security.\n");
    } else {
        printf("Good job! Your password length is strong.\n");
    }

    if (!(strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"))) {
        printf("Add at least one uppercase letter to strengthen your password.\n");
    }

    if (!(strpbrk(password, "abcdefghijklmnopqrstuvwxyz"))) {
        printf("Include at least one lowercase letter for improved strength.\n");
    }

    if (!(strpbrk(password, "0123456789"))) {
        printf("Add at least one digit to make your password stronger.\n");
    }

    if (!(strpbrk(password, "!@#$%^&*()-_=+[]{}/?~`<>;:,'\""))) {
        printf("Include at least one special character to enhance your password strength.\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Brave Password Strength Checker!\n");
    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
  
    // Remove newline character from fgets input
    password[strcspn(password, "\n")] = 0;

    if (is_strong_password(password)) {
        printf("Congratulations! Your password is strong!\n");
    } else {
        printf("Your password could use some improvements:\n");
        display_feedback(password);
    }

    return 0;
}