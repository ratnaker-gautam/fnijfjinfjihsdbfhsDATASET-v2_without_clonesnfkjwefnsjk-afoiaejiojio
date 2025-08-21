//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short. Must be at least %d characters.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    int uppercase = 0, lowercase = 0, digit = 0, special = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(c)) {
            digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?' || c == '-' || c == '+' || c == '=' || c == '^' || c == '_' || c == '~' || c == '|' || c == '\\' || c == ';' || c == ':' || c == '"' || c == '\'' || c == '<' || c == '>' || c == ',' || c == '.' || c == '/') {
            special = 1;
        }
    }

    if (uppercase && lowercase && digit && special) {
        printf("Password is very strong.\n");
    } else if (uppercase && lowercase && digit) {
        printf("Password is strong.\n");
    } else if (uppercase && lowercase || uppercase && digit || lowercase && digit) {
        printf("Password is medium.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}