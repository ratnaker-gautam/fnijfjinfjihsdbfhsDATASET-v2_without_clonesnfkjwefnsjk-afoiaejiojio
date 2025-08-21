//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 100

bool is_password_strong(char *password);

int main() {
    char password[MAX_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}

bool is_password_strong(char *password) {
    int length = strlen(password);
    if (length < 8) {
        return false;
    }
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_digits = 0;
    int num_special_chars = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                num_uppercase++;
            } else {
                num_lowercase++;
            }
        } else if (isdigit(c)) {
            num_digits++;
        } else if (strchr("!@#$%^&*()_-=+;:,.?/", c)!= NULL) {
            num_special_chars++;
        }
    }
    if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_special_chars >= 1) {
        return true;
    } else {
        return false;
    }
}