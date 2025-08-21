//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_NUMBERS 2
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_SPECIAL 1

int check_length(const char *password) {
    return strlen(password) >= MIN_LENGTH;
}

int check_numbers(const char *password) {
    int count = 0;
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) count++;
    }
    return count >= MIN_NUMBERS;
}

int check_uppercase(const char *password) {
    int count = 0;
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) count++;
    }
    return count >= MIN_UPPERCASE;
}

int check_lowercase(const char *password) {
    int count = 0;
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) count++;
    }
    return count >= MIN_LOWERCASE;
}

int check_special(const char *password) {
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;:'\",.<>?/`~";
    for (int i = 0; password[i]; i++) {
        if (strchr(special_chars, password[i])) return 1;
    }
    return 0;
}

int check_password_strength(const char *password) {
    if (!check_length(password)) return 0; // Length check
    if (!check_numbers(password)) return 0; // Numbers check
    if (!check_uppercase(password)) return 0; // Uppercase check
    if (!check_lowercase(password)) return 0; // Lowercase check
    if (!check_special(password)) return 0; // Special characters check
    return 1; // Password is strong
}

void print_strength_result(int strength) {
    if (strength) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak. Please consider meeting the following requirements:\n");
        printf("1. At least %d characters long.\n", MIN_LENGTH);
        printf("2. At least %d numbers.\n", MIN_NUMBERS);
        printf("3. At least %d uppercase letter(s).\n", MIN_UPPERCASE);
        printf("4. At least %d lowercase letter(s).\n", MIN_LOWERCASE);
        printf("5. At least %d special character(s).\n", MIN_SPECIAL);
    }
}

int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    scanf("%99s", password); // Read password, limit to 99 chars

    int strength = check_password_strength(password);
    print_strength_result(strength);

    return 0;
}