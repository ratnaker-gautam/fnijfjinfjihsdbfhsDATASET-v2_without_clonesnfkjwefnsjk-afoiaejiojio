//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000
#define MIN_UPPER 1
#define MIN_LOWER 1
#define MIN_NUMBER 1
#define MIN_SPECIAL 1
#define MIN_LENGTH 8

int is_valid_password(char *password);
int check_password_strength(char *password);

int main() {
    char password[MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    if (is_valid_password(password) && check_password_strength(password)) {
        printf("Password is strong enough.\n");
    } else {
        printf("Password is not strong enough.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i]) && password[i]!= '!' && password[i]!= '@' && password[i]!= '#' && password[i]!= '$' && password[i]!= '%' && password[i]!= '&') {
            return 0;
        }
    }

    return 1;
}

int check_password_strength(char *password) {
    int upper = 0, lower = 0, number = 0, special = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            upper++;
        } else if (islower(password[i])) {
            lower++;
        } else if (isdigit(password[i])) {
            number++;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&') {
            special++;
        }
    }

    if (upper >= MIN_UPPER && lower >= MIN_LOWER && number >= MIN_NUMBER && special >= MIN_SPECIAL) {
        return 1;
    }

    return 0;
}