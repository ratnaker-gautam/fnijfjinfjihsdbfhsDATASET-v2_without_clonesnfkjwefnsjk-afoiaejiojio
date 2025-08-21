//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH + 1];
    int length;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    int upper_case = 0;
    int lower_case = 0;
    int digit = 0;
    int special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isupper(c)) {
            upper_case = 1;
        } else if (islower(c)) {
            lower_case = 1;
        } else if (isdigit(c)) {
            digit = 1;
        } else if (!isalnum(c)) {
            special_char = 1;
        }
    }

    if (!upper_case) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (!lower_case) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (!digit) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    if (!special_char) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}