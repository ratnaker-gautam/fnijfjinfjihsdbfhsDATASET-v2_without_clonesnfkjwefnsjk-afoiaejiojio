//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MIN_LENGTH 8

typedef struct {
    int uppercase;
    int lowercase;
    int digits;
    int special_chars;
    int length;
} password_strength;

int is_uppercase(char c) {
    return (isalpha(c) && isupper(c));
}

int is_lowercase(char c) {
    return (isalpha(c) && islower(c));
}

int is_digit(char c) {
    return isdigit(c);
}

int is_special_char(char c) {
    return (strchr("!@#$%^&*()_+-=[]{}|\\:;\"'<>,.?/~`", c) != NULL);
}

password_strength check_password_strength(const char *password) {
    password_strength strength = {0};
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        fprintf(stderr, "Error: Password too short. Minimum length is %d.\n", MIN_LENGTH);
        exit(EXIT_FAILURE);
    }

    strength.length = length;

    for (int i = 0; password[i] != '\0'; ++i) {
        if (is_uppercase(password[i])) {
            ++strength.uppercase;
        }
        if (is_lowercase(password[i])) {
            ++strength.lowercase;
        }
        if (is_digit(password[i])) {
            ++strength.digits;
        }
        if (is_special_char(password[i])) {
            ++strength.special_chars;
        }
    }

    return strength;
}

void print_password_strength(const password_strength *strength) {
    printf("The password '%s' is %d characters long.\n", strength->length > MIN_LENGTH ? "strong" : "weak", strength->length);
    printf("It contains %d uppercase letters, %d lowercase letters, %d digits, and %d special characters.\n", strength->uppercase, strength->lowercase, strength->digits, strength->special_chars);

    int total_strength = (strength->uppercase + strength->lowercase + strength->digits + strength->special_chars) / strength->length * 100;

    if (total_strength >= 70) {
        printf("This is a %s password.\n", total_strength >= 90 ? "very strong" : "strong");
    } else {
        printf("This is a %s password.\n", total_strength >= 50 ? "weak" : "very weak");
    }

    printf("Your love is %s than your password.\n", total_strength >= 70 ? "as" : "less");
}

int main() {
    char password[128];
    password_strength strength;

    printf("Enter your romantic password: ");
    fgets(password, sizeof(password), stdin);

    strength = check_password_strength(password);
    print_password_strength(&strength);

    return EXIT_SUCCESS;
}