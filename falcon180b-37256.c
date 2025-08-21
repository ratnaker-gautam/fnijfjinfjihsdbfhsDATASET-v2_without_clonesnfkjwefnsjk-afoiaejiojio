//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?' || c == '-' || c == '+' || c == '=' || c == '~' || c == '^' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == '{' || c == '}' || c == '[' || c == ']' || c == '(' || c == ')' || c == '<' || c == '>' || c == ',' || c == '.' || c == '/' || c == '?') {
            has_special_char = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain an uppercase letter.\n");
        return 1;
    }

    if (!has_lowercase) {
        printf("Password must contain a lowercase letter.\n");
        return 1;
    }

    if (!has_number) {
        printf("Password must contain a number.\n");
        return 1;
    }

    if (!has_special_char) {
        printf("Password must contain a special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}