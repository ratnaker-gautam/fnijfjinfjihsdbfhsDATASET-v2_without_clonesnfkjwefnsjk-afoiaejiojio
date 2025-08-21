//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define PASSWORD_LENGTH_MIN 8
#define PASSWORD_LENGTH_MAX 32

bool is_valid_password(char* password) {
    // Check if password length is within bounds
    if (strlen(password) < PASSWORD_LENGTH_MIN || strlen(password) > PASSWORD_LENGTH_MAX) {
        return false;
    }

    // Check for common patterns
    if (strstr(password, "password")!= NULL || strstr(password, "123456")!= NULL || strstr(password, "qwerty")!= NULL) {
        return false;
    }

    // Check for repeated characters
    char* repeated_chars = strstr(password, "aaa");
    while (repeated_chars!= NULL) {
        repeated_chars = strstr(repeated_chars + 1, "aaa");
    }
    if (repeated_chars!= NULL) {
        return false;
    }

    // Check for consecutive characters
    int consecutive_chars = 0;
    for (int i = 0; i < strlen(password) - 1; i++) {
        if (isalpha(password[i]) && isalpha(password[i + 1]) && password[i] == password[i + 1]) {
            consecutive_chars++;
        }
    }
    if (consecutive_chars > 2) {
        return false;
    }

    // Check for special characters
    if (!strpbrk(password, "!@#$%^&*()_+")) {
        return false;
    }

    // Check for uppercase and lowercase characters
    if (!isalpha(password[0]) ||!isalpha(password[strlen(password) - 1])) {
        return false;
    }

    return true;
}

int main() {
    char password[PASSWORD_LENGTH_MAX];
    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH_MAX, stdin);

    if (is_valid_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}