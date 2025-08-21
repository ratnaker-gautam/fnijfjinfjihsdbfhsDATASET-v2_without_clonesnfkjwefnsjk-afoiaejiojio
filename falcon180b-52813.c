//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 50

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_count = 0;
    int valid_input = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    // Remove newline character
    password[strcspn(password, "\n")] = '\0';

    length = strlen(password);

    if (length < 8 || length > MAX_PASSWORD_LENGTH) {
        printf("Password must be between 8 and %d characters long.\n", MAX_PASSWORD_LENGTH);
        return 1;
    }

    uppercase_count = 0;
    lowercase_count = 0;
    digit_count = 0;
    special_count = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isupper(c)) {
            uppercase_count++;
        } else if (islower(c)) {
            lowercase_count++;
        } else if (isdigit(c)) {
            digit_count++;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '+' || c == '=' || c == '?' || c == '^' || c == '{' || c == '}' || c == '[' || c == ']' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == '<' || c == '>' || c == ',') {
            special_count++;
        }
    }

    if (uppercase_count == 0 || lowercase_count == 0 || digit_count == 0 || special_count == 0) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");

    return 0;
}