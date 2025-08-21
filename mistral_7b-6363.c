//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MIN_LENGTH 8

bool is_password_strong(const char *password) {
    size_t length = strlen(password);

    if (length < MIN_LENGTH) {
        return false;
    }

    int lowercase_count = 0;
    int uppercase_count = 0;
    int digit_count = 0;
    int special_char_count = 0;

    for (size_t i = 0; password[i] != '\0'; ++i) {
        if (isdigit(password[i])) {
            ++digit_count;
        } else if (isalpha(password[i])) {
            if (islower(password[i])) {
                ++lowercase_count;
            } else {
                ++uppercase_count;
            }
        } else {
            ++special_char_count;
        }
    }

    return lowercase_count > 0 && uppercase_count > 0 && digit_count > 0 && special_char_count > 0;
}

int main(void) {
    char password[128];

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (is_password_strong(password)) {
        printf("Strong password!\n");
    } else {
        printf("Weak password. Please add at least one lowercase letter,\n");
        printf("one uppercase letter, one digit, and one special character.\n");
    }

    return 0;
}