//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_PASSWORD_LEN 100

bool is_alpha(char c) {
    return isalpha(c);
}

bool is_digit(char c) {
    return isdigit(c);
}

bool is_special_char(char c) {
    return c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*';
}

int main() {
    char password[MAX_PASSWORD_LEN];
    int len;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LEN, stdin);
    len = strlen(password);

    if (len < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    if (!is_alpha(password[0])) {
        printf("Password must start with an alphabet.\n");
        return 1;
    }

    if (!is_digit(password[len - 1])) {
        printf("Password must end with a digit.\n");
        return 1;
    }

    int alpha_count = 0;
    int digit_count = 0;
    int special_count = 0;

    for (int i = 0; i < len; i++) {
        if (is_alpha(password[i])) {
            alpha_count++;
        } else if (is_digit(password[i])) {
            digit_count++;
        } else if (is_special_char(password[i])) {
            special_count++;
        }
    }

    if (alpha_count < 3) {
        printf("Password must contain at least 3 alphabets.\n");
        return 1;
    }

    if (digit_count < 2) {
        printf("Password must contain at least 2 digits.\n");
        return 1;
    }

    if (special_count < 2) {
        printf("Password must contain at least 2 special characters.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}