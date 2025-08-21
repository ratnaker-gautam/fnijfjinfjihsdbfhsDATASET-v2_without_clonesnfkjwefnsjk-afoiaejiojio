//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64

// Function to count the number of uppercase letters in a string
int count_uppercase(char* password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of lowercase letters in a string
int count_lowercase(char* password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of digits in a string
int count_digits(char* password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of special characters in a string
int count_special_chars(char* password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            count++;
        }
    }
    return count;
}

// Function to check the strength of a password
void check_password_strength(char* password) {
    int uppercase_count = count_uppercase(password);
    int lowercase_count = count_lowercase(password);
    int digit_count = count_digits(password);
    int special_char_count = count_special_chars(password);

    printf("Password strength: ");
    if (uppercase_count > 0 && lowercase_count > 0 && digit_count > 0 && special_char_count > 0) {
        printf("Strong\n");
    } else if ((uppercase_count > 0 || lowercase_count > 0) && (digit_count > 0 || special_char_count > 0)) {
        printf("Moderate\n");
    } else if (uppercase_count > 0 || lowercase_count > 0 || digit_count > 0 || special_char_count > 0) {
        printf("Weak\n");
    } else {
        printf("Very weak\n");
    }
}

// Function to generate a random password
void generate_password(char* password) {
    const char alphanumeric_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    const int alphanumeric_chars_length = strlen(alphanumeric_chars);

    for (int i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        password[i] = alphanumeric_chars[rand() % alphanumeric_chars_length];
    }
    password[MAX_PASSWORD_LENGTH - 1] = '\0';
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    generate_password(password);

    printf("Your password is: %s\n", password);

    check_password_strength(password);

    return 0;
}