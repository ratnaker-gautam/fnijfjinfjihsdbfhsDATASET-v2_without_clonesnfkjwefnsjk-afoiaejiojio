//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define PASSWORD_LENGTH 8
#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 20

#define PASSWORD_WEAK 1
#define PASSWORD_MEDIUM 2
#define PASSWORD_STRONG 3

int is_password_strong(char *password) {
    int length = strlen(password);
    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return PASSWORD_WEAK;
    }
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        }
        else if (isdigit(c)) {
            has_digit = 1;
        }
        else {
            has_special = 1;
        }
    }
    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        return PASSWORD_MEDIUM;
    }
    return PASSWORD_STRONG;
}

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    int strength = is_password_strong(password);
    switch (strength) {
        case PASSWORD_WEAK:
            printf("Weak password. Please choose a stronger password.\n");
            break;
        case PASSWORD_MEDIUM:
            printf("Medium strength password. Consider adding more complexity.\n");
            break;
        case PASSWORD_STRONG:
            printf("Strong password. Well done!\n");
            break;
    }
    return 0;
}