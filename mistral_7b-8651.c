//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 50
#define SPECIAL_CHARS "!@#$%^&*()-+={}[]|\\:;\"<>,.?/~`"

bool is_valid_password(char *password) {
    bool has_upper = false;
    bool has_lower = false;
    bool has_digit = false;
    bool has_special = false;
    bool has_consecutive_repeated = false;
    bool contains_space = false;

    int length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (has_lower)
                has_consecutive_repeated = true;
            has_lower = true;
        } else if (isdigit(password[i])) {
            if (has_digit)
                has_consecutive_repeated = true;
            has_digit = true;
        } else if (strchr(SPECIAL_CHARS, password[i])) {
            if (has_special)
                has_consecutive_repeated = true;
            has_special = true;
        } else if (isspace(password[i])) {
            contains_space = true;
        } else if (i > 0 && password[i] == password[i - 1]) {
            has_consecutive_repeated = true;
        }

        if (!has_upper && isupper(password[i])) {
            has_upper = true;
        }
    }

    if (length < 8)
        return false;

    if (!has_upper || !has_lower || !has_digit || !has_special)
        return false;

    if (has_consecutive_repeated)
        return false;

    if (contains_space)
        return false;

    return true;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    bool valid;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    valid = is_valid_password(password);

    if (valid)
        printf("Password is valid.\n");
    else
        printf("Password is not valid.\n");

    return 0;
}