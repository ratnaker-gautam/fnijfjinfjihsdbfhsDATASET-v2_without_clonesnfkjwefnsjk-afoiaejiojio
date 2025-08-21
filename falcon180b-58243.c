//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100 // Maximum length of password

int main() {
    char password[MAX_LENGTH];
    int length, i;
    int uppercase = 0, lowercase = 0, number = 0, special = 0;
    int weak = 0, strong = 0;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            number = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')' || password[i] == '-' || password[i] == '_' || password[i] == '+' || password[i] == '=' || password[i] == '{' || password[i] == '}' || password[i] == '[' || password[i] == ']' || password[i] == '|' || password[i] == ';' || password[i] == ':' || password[i] == '"' || password[i] == '\'' || password[i] == '<' || password[i] == '>' || password[i] == ',') {
            special = 1;
        }
    }

    if (length < 8) {
        printf("Weak password: Password should be at least 8 characters long.\n");
        weak = 1;
    } else if (length >= 8 && length <= 12) {
        printf("Moderate password: Password is between 8 and 12 characters long.\n");
    } else if (length > 12) {
        printf("Strong password: Password is at least 12 characters long.\n");
        strong = 1;
    }

    if (uppercase && lowercase && number && special) {
        printf("Password contains uppercase letters, lowercase letters, numbers, and special characters.\n");
    } else {
        printf("Password should contain uppercase letters, lowercase letters, numbers, and special characters.\n");
    }

    if (weak) {
        printf("Password is weak.\n");
    } else if (strong) {
        printf("Password is strong.\n");
    } else {
        printf("Password is moderate.\n");
    }

    return 0;
}