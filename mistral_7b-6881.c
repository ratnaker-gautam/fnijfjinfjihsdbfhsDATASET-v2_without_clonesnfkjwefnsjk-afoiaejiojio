//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define WEAK_THRESHOLD 6

bool is_digit(char c) {
    return (c >= '0' && c <= '9');
}

bool is_lower(char c) {
    return (c >= 'a' && c <= 'z');
}

bool is_upper(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool is_alphanumeric(char c) {
    return (is_digit(c) || is_lower(c) || is_upper(c));
}

int password_strength(const char *password) {
    int length = strlen(password);
    int digits = 0, lower_case = 0, upper_case = 0;

    for (int i = 0; password[i]; i++) {
        if (is_digit(password[i])) digits++;
        if (is_lower(password[i])) lower_case++;
        if (is_upper(password[i])) upper_case++;
    }

    int strength = 0;
    if (length >= MIN_LENGTH) strength++;
    if (digits >= WEAK_THRESHOLD) strength++;
    if (lower_case >= WEAK_THRESHOLD) strength++;
    if (upper_case >= WEAK_THRESHOLD) strength++;

    return strength;
}

void print_password_strength(const char *password) {
    int strength = password_strength(password);
    switch (strength) {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Moderate\n");
            break;
        case 2:
            printf("Strong\n");
            break;
        case 3:
            printf("Very Strong\n");
            break;
        default:
            printf("Error: invalid password strength value\n");
            break;
    }
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    print_password_strength(password);

    return 0;
}