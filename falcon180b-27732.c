//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 1024

int is_password_strong(char* password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '+' || c == '=' || c == '[' || c == ']' || c == '{' || c == '}' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',' || c == '.' || c == '<' || c == '>' || c == '/' || c == '?' || c == '~') {
            has_special_char = 1;
        }
    }

    if (length < 8) {
        return 0;
    } else if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special_char) {
        return 1;
    } else {
        return 2;
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int strength = is_password_strong(password);

    switch (strength) {
        case 0:
            printf("Password is too short.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is strong.\n");
            break;
    }

    return 0;
}