//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 20

int check_password_strength(char *password) {
    int score = 0;
    int len = strlen(password);

    // Check for length
    if (len < 8) {
        return 0;
    }

    // Check for letters and digits
    int has_letters = 0, has_digits = 0;
    for (int i = 0; i < len; i++) {
        if (isalpha(password[i])) {
            has_letters = 1;
        } else if (isdigit(password[i])) {
            has_digits = 1;
        }
    }
    if (!has_letters || !has_digits) {
        return 0;
    }

    // Check for special characters
    int has_special = 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum(password[i])) {
            has_special = 1;
        }
    }
    if (!has_special) {
        return 0;
    }

    // Check for sequential characters
    int is_sequential = 0;
    for (int i = 0; i < len - 1; i++) {
        if (password[i] == password[i + 1] - 1) {
            is_sequential = 1;
        }
    }
    if (is_sequential) {
        return 0;
    }

    // Check for common sequences
    int is_common_sequence = 0;
    for (int i = 0; i < len - 2; i++) {
        if (password[i] == 'q' && password[i + 1] == 'w' && password[i + 2] == 'e') {
            is_common_sequence = 1;
        } else if (password[i] == 'a' && password[i + 1] == 's' && password[i + 2] == 'd') {
            is_common_sequence = 1;
        } else if (password[i] == 'z' && password[i + 1] == 'x' && password[i + 2] == 'c') {
            is_common_sequence = 1;
        }
    }
    if (is_common_sequence) {
        return 0;
    }

    // Check for repetition
    int is_repetition = 0;
    for (int i = 0; i < len - 1; i++) {
        if (password[i] == password[i + 1]) {
            is_repetition = 1;
        }
    }
    if (is_repetition) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    int score = check_password_strength(password);
    if (score == 1) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
    }

    return 0;
}