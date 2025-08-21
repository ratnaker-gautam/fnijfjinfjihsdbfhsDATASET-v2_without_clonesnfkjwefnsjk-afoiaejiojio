//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_num(char c) {
    return (c >= '0' && c <= '9');
}

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_special(char c) {
    return (c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*');
}

int is_valid_password(char *password) {
    int length = strlen(password);
    if (length < 8 || length > MAX_LENGTH) {
        return 0;
    }
    int has_num = 0, has_alpha = 0, has_special = 0;
    for (int i = 0; i < length; i++) {
        if (is_num(password[i])) {
            has_num = 1;
        } else if (is_alpha(password[i])) {
            has_alpha = 1;
        } else if (is_special(password[i])) {
            has_special = 1;
        }
    }
    if (!has_num ||!has_alpha ||!has_special) {
        return 0;
    }
    return 1;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    if (is_valid_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak.\n");
    }
    return 0;
}