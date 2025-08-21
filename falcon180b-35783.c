//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 20

int is_valid_password(char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char* password) {
    int length = strlen(password);
    int uppercase_count = 0;
    int lowercase_count = 0;
    int number_count = 0;
    int special_character_count = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            number_count++;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*') {
            special_character_count++;
        }
    }

    if (length >= 8 && uppercase_count >= 1 && lowercase_count >= 1 && number_count >= 1 && special_character_count >= 1) {
        return 1;
    } else {
        return 0;
    }
}