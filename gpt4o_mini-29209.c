//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_DIGITS 1
#define MIN_SPECIAL 1

// Function prototypes
int check_length(const char* password);
int check_uppercase(const char* password);
int check_lowercase(const char* password);
int check_digits(const char* password);
int check_special(const char* password);
void evaluate_password(const char* password);

int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline

    evaluate_password(password);
    
    return 0;
}

// Function to check the length of the password
int check_length(const char* password) {
    return strlen(password) >= MIN_LENGTH;
}

// Function to check the number of uppercase letters
int check_uppercase(const char* password) {
    int count = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            count++;
        }
    }
    return count >= MIN_UPPERCASE;
}

// Function to check the number of lowercase letters
int check_lowercase(const char* password) {
    int count = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            count++;
        }
    }
    return count >= MIN_LOWERCASE;
}

// Function to check the number of digits
int check_digits(const char* password) {
    int count = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            count++;
        }
    }
    return count >= MIN_DIGITS;
}

// Function to check the number of special characters
int check_special(const char* password) {
    int count = 0;
    const char* special_chars = "!@#$%^&*()-_+=~`[]{}|;:'\",.<>?/";

    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i])) {
            count++;
        }
    }
    return count >= MIN_SPECIAL;
}

// Function to evaluate password strength
void evaluate_password(const char* password) {
    int length_check = check_length(password);
    int upper_check = check_uppercase(password);
    int lower_check = check_lowercase(password);
    int digit_check = check_digits(password);
    int special_check = check_special(password);

    printf("Password strength evaluation:\n");
    printf(" - Length (minimum %d characters): %s\n", MIN_LENGTH, length_check ? "Valid" : "Invalid");
    printf(" - Uppercase letters (minimum %d): %s\n", MIN_UPPERCASE, upper_check ? "Valid" : "Invalid");
    printf(" - Lowercase letters (minimum %d): %s\n", MIN_LOWERCASE, lower_check ? "Valid" : "Invalid");
    printf(" - Digits (minimum %d): %s\n", MIN_DIGITS, digit_check ? "Valid" : "Invalid");
    printf(" - Special characters (minimum %d): %s\n", MIN_SPECIAL, special_check ? "Valid" : "Invalid");

    if (length_check && upper_check && lower_check && digit_check && special_check) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak, please consider using a stronger one.\n");
    }
}