//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

#define PASSWORD_WEAK 1
#define PASSWORD_MEDIUM 2
#define PASSWORD_STRONG 3

int password_strength(char *password) {
    int length = strlen(password);
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_character_count = 0;

    if (length < MIN_PASSWORD_LENGTH) {
        return PASSWORD_WEAK;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            digit_count++;
        } else {
            special_character_count++;
        }
    }

    if (length > 12 && (uppercase_count + lowercase_count + digit_count + special_character_count) >= 3) {
        return PASSWORD_STRONG;
    } else if (length > 8 && (uppercase_count + lowercase_count + digit_count + special_character_count) >= 2) {
        return PASSWORD_MEDIUM;
    }

    return PASSWORD_WEAK;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_strength_level;
    char feedback[100];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_strength_level = password_strength(password);

    switch (password_strength_level) {
        case PASSWORD_WEAK:
            strcpy(feedback, "Weak");
            break;
        case PASSWORD_MEDIUM:
            strcpy(feedback, "Medium");
            break;
        case PASSWORD_STRONG:
            strcpy(feedback, "Strong");
            break;
    }

    printf("Password strength: %s\n", feedback);

    return 0;
}