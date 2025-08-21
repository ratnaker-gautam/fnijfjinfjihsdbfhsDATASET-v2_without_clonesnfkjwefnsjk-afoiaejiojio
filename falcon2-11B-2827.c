//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 6

void checkPasswordStrength(const char* password) {
    int passwordLength = strlen(password);

    if (passwordLength < MIN_PASSWORD_LENGTH) {
        printf("Password length must be at least %d characters.\n", MIN_PASSWORD_LENGTH);
        return;
    }

    char* firstChar = strtok(password, " ");
    char* secondChar = strtok(NULL, " ");

    if (firstChar[0] == secondChar[0]) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return;
    }

    if (strchr(firstChar, 'a') == NULL || strchr(firstChar, 'A') == NULL || strchr(firstChar, '0') == NULL || strchr(firstChar, '1') == NULL || strchr(firstChar, '2') == NULL || strchr(firstChar, '3') == NULL || strchr(firstChar, '4') == NULL || strchr(firstChar, '5') == NULL || strchr(firstChar, '6') == NULL || strchr(firstChar, '7') == NULL || strchr(firstChar, '8') == NULL || strchr(firstChar, '9') == NULL) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return;
    }

    if (strchr(secondChar, 'a') == NULL || strchr(secondChar, 'A') == NULL || strchr(secondChar, '0') == NULL || strchr(secondChar, '1') == NULL || strchr(secondChar, '2') == NULL || strchr(secondChar, '3') == NULL || strchr(secondChar, '4') == NULL || strchr(secondChar, '5') == NULL || strchr(secondChar, '6') == NULL || strchr(secondChar, '7') == NULL || strchr(secondChar, '8') == NULL || strchr(secondChar, '9') == NULL) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return;
    }

    if (strchr(firstChar, '!') == NULL || strchr(firstChar, '@') == NULL || strchr(firstChar, '#') == NULL || strchr(firstChar, '$') == NULL || strchr(firstChar, '%') == NULL || strchr(firstChar, '^') == NULL || strchr(firstChar, '&') == NULL || strchr(firstChar, '*') == NULL || strchr(firstChar, '(') == NULL || strchr(firstChar, ')') == NULL || strchr(firstChar, '_') == NULL || strchr(firstChar, '+') == NULL || strchr(firstChar, '-') == NULL || strchr(firstChar, '=') == NULL || strchr(firstChar, '[') == NULL || strchr(firstChar, ']') == NULL || strchr(firstChar, '{') == NULL || strchr(firstChar, '}') == NULL) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return;
    }

    if (strchr(secondChar, '!') == NULL || strchr(secondChar, '@') == NULL || strchr(secondChar, '#') == NULL || strchr(secondChar, '$') == NULL || strchr(secondChar, '%') == NULL || strchr(secondChar, '^') == NULL || strchr(secondChar, '&') == NULL || strchr(secondChar, '*') == NULL || strchr(secondChar, '(') == NULL || strchr(secondChar, ')') == NULL || strchr(secondChar, '_') == NULL || strchr(secondChar, '+') == NULL || strchr(secondChar, '-') == NULL || strchr(secondChar, '=') == NULL || strchr(secondChar, '[') == NULL || strchr(secondChar, ']') == NULL || strchr(secondChar, '{') == NULL || strchr(secondChar, '}') == NULL) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return;
    }

    printf("Password strength is: ");
    if (passwordLength >= MAX_PASSWORD_LENGTH) {
        printf("Excellent\n");
    } else if (passwordLength >= MIN_PASSWORD_LENGTH) {
        printf("Good\n");
    } else {
        printf("Poor\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    checkPasswordStrength(password);

    return 0;
}