//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 32
#define PASSWORD_MIN_NUMBERS 1
#define PASSWORD_MIN_UPPERCASE 1
#define PASSWORD_MIN_LOWERCASE 1
#define PASSWORD_MIN_SPECIAL_CHARS 1

int is_number(char c) {
    return isdigit(c);
}

int is_uppercase(char c) {
    return isupper(c);
}

int is_lowercase(char c) {
    return islower(c);
}

int is_special_char(char c) {
    return!isalnum(c);
}

int is_password_valid(char* password) {
    int length = strlen(password);
    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return 0;
    }
    int num_numbers = 0;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_special_chars = 0;
    for (int i = 0; i < length; i++) {
        if (is_number(password[i])) {
            num_numbers++;
        } else if (is_uppercase(password[i])) {
            num_uppercase++;
        } else if (is_lowercase(password[i])) {
            num_lowercase++;
        } else if (is_special_char(password[i])) {
            num_special_chars++;
        }
    }
    if (num_numbers < PASSWORD_MIN_NUMBERS || num_uppercase < PASSWORD_MIN_UPPERCASE || num_lowercase < PASSWORD_MIN_LOWERCASE || num_special_chars < PASSWORD_MIN_SPECIAL_CHARS) {
        return 0;
    }
    return 1;
}

int main() {
    char password[PASSWORD_MAX_LENGTH];
    printf("Enter password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);
    if (is_password_valid(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}