//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LEN 8
#define MIN_DIGITS 2
#define MIN_SPECIAL_CHARS 2

int is_digit(char c) {
    return isdigit(c);
}

int is_special_char(char c) {
    static const char special_chars[] = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    int i;

    for (i = 0; special_chars[i] && special_chars[i] != c; i++);

    return i != sizeof(special_chars);
}

int password_strength(const char* password) {
    int len = strlen(password);
    int digits = 0, special_chars = 0;

    for (int i = 0; password[i]; i++) {
        if (is_digit(password[i])) {
            digits++;
        }

        if (is_special_char(password[i])) {
            special_chars++;
        }
    }

    return len >= MIN_LEN && digits >= MIN_DIGITS && special_chars >= MIN_SPECIAL_CHARS;
}

int main() {
    char password[100];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    password[strcspn(password, "\n")] = '\0';

    if (password_strength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak. Please make it longer, contain at least 2 digits and 2 special characters.\n");
    }

    return 0;
}