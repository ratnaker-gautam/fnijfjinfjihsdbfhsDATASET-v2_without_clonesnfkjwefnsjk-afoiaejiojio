//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_punctuation(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']' || c == '?' || c == ':' || c == ';' || c == '"' || c == '"' || c == '<' || c == '>' || c == ',' || c == '.' || c == '/' || c == '|');
}

int is_special(char c) {
    return (is_lowercase(c) || is_uppercase(c) || is_digit(c) || is_punctuation(c));
}

int is_password_valid(char *password) {
    int i;
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int punctuation = 0;
    int special = 0;

    for (i = 0; i < strlen(password); i++) {
        if (is_lowercase(password[i])) {
            lowercase++;
        }
        if (is_uppercase(password[i])) {
            uppercase++;
        }
        if (is_digit(password[i])) {
            digit++;
        }
        if (is_punctuation(password[i])) {
            punctuation++;
        }
        if (is_special(password[i])) {
            special++;
        }
    }

    if ((lowercase == 0 || uppercase == 0 || digit == 0 || punctuation == 0) && special == 0) {
        return 0;
    } else {
        return 1;
    }
}

int main() {
    char password[100];

    printf("Enter a password: ");
    fgets(password, 100, stdin);

    if (is_password_valid(password)) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}