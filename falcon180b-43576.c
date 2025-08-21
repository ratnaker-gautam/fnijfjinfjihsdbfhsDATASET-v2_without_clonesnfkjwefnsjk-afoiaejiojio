//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 16

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    int length;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        printf("Error: Password must be between %d and %d characters long.\n", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?') {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        printf("Weak password: Missing one or more of uppercase letters, lowercase letters, digits, or special characters.\n");
        return 1;
    }

    if (length <= 12) {
        printf("Weak password: Too short.\n");
        return 1;
    }

    if (has_repeated_chars(password)) {
        printf("Weak password: Contains repeated characters.\n");
        return 1;
    }

    printf("Strong password.\n");
    return 0;
}

int has_repeated_chars(char* str) {
    int len = strlen(str);
    int count[256] = {0};

    for (int i = 0; i < len; i++) {
        count[str[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (count[i] > 1) {
            return 1;
        }
    }

    return 0;
}