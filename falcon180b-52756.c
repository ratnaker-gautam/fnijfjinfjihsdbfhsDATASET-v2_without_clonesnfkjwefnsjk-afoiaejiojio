//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 20
#define MIN_PASSWORD_LENGTH 8
#define LOWER_CASE_CHARS "abcdefghijklmnopqrstuvwxyz"
#define UPPER_CASE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define NUMERIC_CHARS "0123456789"
#define SPECIAL_CHARS "!@#$%^&*()_+-=[]{}\\|;':\",.<>/?"

int main() {
    char password[MAX_PASSWORD_LENGTH] = {0};
    int password_length = 0;
    int lower_case_count = 0;
    int upper_case_count = 0;
    int numeric_count = 0;
    int special_count = 0;
    int total_count = 0;
    int is_strong = 0;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    for (int i = 0; i < password_length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (islower(c)) {
                lower_case_count++;
            } else if (isupper(c)) {
                upper_case_count++;
            }
        } else if (isdigit(c)) {
            numeric_count++;
        } else {
            char *p = strchr(SPECIAL_CHARS, c);
            if (p!= NULL) {
                special_count++;
            }
        }

        total_count++;
    }

    if (lower_case_count > 0 && upper_case_count > 0 && numeric_count > 0 && special_count > 0) {
        is_strong = 1;
    }

    printf("Password strength: ");

    if (is_strong) {
        printf("Strong\n");
    } else {
        printf("Weak\n");
    }

    return 0;
}