//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
/* A unique C Password Strength Checker example program in a Dennis Ritchie style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LEN 100
#define MIN_PASSWORD_LEN 8
#define MIN_NUMERIC_COUNT 2
#define MIN_UPPERCASE_COUNT 2
#define MIN_LOWERCASE_COUNT 2
#define MIN_SPECIAL_CHAR_COUNT 2

int main(int argc, char *argv[]) {
    char password[MAX_PASSWORD_LEN];
    int password_len;
    int numeric_count = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int special_char_count = 0;
    int i;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LEN, stdin);
    password_len = strlen(password);

    for (i = 0; i < password_len; i++) {
        if (isdigit(password[i])) {
            numeric_count++;
        } else if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else {
            special_char_count++;
        }
    }

    if (password_len < MIN_PASSWORD_LEN) {
        printf("Password too short.\n");
        return 1;
    } else if (numeric_count < MIN_NUMERIC_COUNT) {
        printf("Password does not contain enough numbers.\n");
        return 1;
    } else if (uppercase_count < MIN_UPPERCASE_COUNT) {
        printf("Password does not contain enough uppercase letters.\n");
        return 1;
    } else if (lowercase_count < MIN_LOWERCASE_COUNT) {
        printf("Password does not contain enough lowercase letters.\n");
        return 1;
    } else if (special_char_count < MIN_SPECIAL_CHAR_COUNT) {
        printf("Password does not contain enough special characters.\n");
        return 1;
    } else {
        printf("Password is strong!\n");
        return 0;
    }
}