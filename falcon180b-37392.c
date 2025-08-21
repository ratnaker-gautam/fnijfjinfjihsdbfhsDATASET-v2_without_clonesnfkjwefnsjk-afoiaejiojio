//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    int length = strlen(password);
    int uppercase = 0, lowercase = 0, digits = 0, special = 0;
    int score = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (c >= 'a' && c <= 'z') {
                lowercase = 1;
            } else {
                uppercase = 1;
            }
        } else if (isdigit(c)) {
            digits = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '+' || c == '=' || c == '[' || c == ']' || c == '{' || c == '}' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',' || c == '.' || c == '/' || c == '?' || c == '<' || c == '>' || c == '~') {
            special = 1;
        }
    }

    if (length >= 8) {
        score += 2;
    } else {
        printf("Password should be at least 8 characters long.\n");
    }

    if (uppercase && lowercase) {
        score += 2;
    } else {
        printf("Password should contain both uppercase and lowercase letters.\n");
    }

    if (digits) {
        score += 2;
    } else {
        printf("Password should contain at least one digit.\n");
    }

    if (special) {
        score += 2;
    } else {
        printf("Password should contain at least one special character.\n");
    }

    if (score >= 8) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}