//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
    } else if (length > 20) {
        printf("Password is too long.\n");
    } else {
        int has_uppercase = 0;
        int has_lowercase = 0;
        int has_digit = 0;
        int has_special = 0;

        for (int i = 0; i < length; i++) {
            char c = password[i];

            if (isupper(c)) {
                has_uppercase = 1;
            } else if (islower(c)) {
                has_lowercase = 1;
            } else if (isdigit(c)) {
                has_digit = 1;
            } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '+' || c == '=' || c == '{' || c == '}' || c == '[' || c == ']' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',' || c == '.' || c == '/' || c == '?' || c == '<' || c == '>') {
                has_special = 1;
            }
        }

        if (!has_uppercase) {
            printf("Password must contain at least one uppercase letter.\n");
        } else if (!has_lowercase) {
            printf("Password must contain at least one lowercase letter.\n");
        } else if (!has_digit) {
            printf("Password must contain at least one digit.\n");
        } else if (!has_special) {
            printf("Password must contain at least one special character.\n");
        } else {
            printf("Password is strong.\n");
        }
    }

    return 0;
}