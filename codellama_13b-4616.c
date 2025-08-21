//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPERCASE 2
#define MIN_LOWERCASE 2
#define MIN_DIGITS 2
#define MIN_SPECIAL_CHARS 2

int main(void) {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_digits = 0;
    int num_special_chars = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Check if password is within length requirements
    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short\n");
        return 1;
    }

    // Check if password contains at least 2 uppercase characters
    for (int i = 0; i < password_length; i++) {
        if (isupper(password[i])) {
            num_uppercase++;
        }
    }
    if (num_uppercase < MIN_UPPERCASE) {
        printf("Password does not contain enough uppercase characters\n");
        return 1;
    }

    // Check if password contains at least 2 lowercase characters
    for (int i = 0; i < password_length; i++) {
        if (islower(password[i])) {
            num_lowercase++;
        }
    }
    if (num_lowercase < MIN_LOWERCASE) {
        printf("Password does not contain enough lowercase characters\n");
        return 1;
    }

    // Check if password contains at least 2 digits
    for (int i = 0; i < password_length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        }
    }
    if (num_digits < MIN_DIGITS) {
        printf("Password does not contain enough digits\n");
        return 1;
    }

    // Check if password contains at least 2 special characters
    for (int i = 0; i < password_length; i++) {
        if (!isalnum(password[i])) {
            num_special_chars++;
        }
    }
    if (num_special_chars < MIN_SPECIAL_CHARS) {
        printf("Password does not contain enough special characters\n");
        return 1;
    }

    // If all checks pass, print success message
    printf("Password is strong and secure\n");

    return 0;
}