//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LENGTH_MIN 8
#define LENGTH_MAX 20
#define UPPER_CASE 1
#define LOWER_CASE 2
#define DIGIT 4
#define SPECIAL 8

int is_valid_password(char *password);

int main() {
    char password[LENGTH_MAX];

    printf("Enter password: ");
    fgets(password, LENGTH_MAX, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int upper_case_count = 0;
    int lower_case_count = 0;
    int digit_count = 0;
    int special_count = 0;

    if (length < LENGTH_MIN || length > LENGTH_MAX) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                upper_case_count++;
            } else {
                lower_case_count++;
            }
        } else if (isdigit(c)) {
            digit_count++;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?' || c == '/') {
            special_count++;
        }
    }

    if (upper_case_count >= 1 && lower_case_count >= 1 && digit_count >= 1 && special_count >= 1) {
        return 1;
    } else {
        return 0;
    }
}