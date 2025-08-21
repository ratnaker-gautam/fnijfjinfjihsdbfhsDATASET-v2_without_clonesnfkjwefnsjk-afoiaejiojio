//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

int check_password_strength(char* password) {
    int length = strlen(password);
    int upper_case_count = 0;
    int lower_case_count = 0;
    int digit_count = 0;
    int special_count = 0;

    if (length < 8) {
        return 1;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_case_count++;
        } else if (islower(password[i])) {
            lower_case_count++;
        } else if (isdigit(password[i])) {
            digit_count++;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')' || password[i] == '-' || password[i] == '_' || password[i] == '+' || password[i] == '=' || password[i] == '[' || password[i] == ']' || password[i] == '{' || password[i] == '}' || password[i] == '|' || password[i] == ';' || password[i] == ':' || password[i] == '"' || password[i] == '\'' || password[i] == '<' || password[i] == '>' || password[i] == '?' || password[i] == '~' || password[i] == ',') {
            special_count++;
        }
    }

    if (upper_case_count == 0 || lower_case_count == 0 || digit_count == 0 || special_count == 0) {
        return 2;
    }

    return 0;
}

int main() {
    char password[MAX_LENGTH];
    int strength;

    printf("Enter your password: ");
    scanf("%s", password);

    strength = check_password_strength(password);

    switch (strength) {
        case 1:
            printf("Password is too short.\n");
            break;
        case 2:
            printf("Password is not strong enough.\n");
            break;
        default:
            printf("Password is strong.\n");
            break;
    }

    return 0;
}