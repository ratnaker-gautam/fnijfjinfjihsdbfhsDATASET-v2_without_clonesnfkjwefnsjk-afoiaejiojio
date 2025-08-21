//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char password[100];
    int len = 0;
    int min_length = 8;
    int upper_case = 0;
    int lower_case = 0;
    int digit = 0;
    int special_char = 0;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    len = strlen(password);

    if (len < min_length) {
        printf("Password is too short.\n");
        return 1;
    }

    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (isupper(c)) {
            upper_case++;
        } else if (islower(c)) {
            lower_case++;
        } else if (isdigit(c)) {
            digit++;
        } else {
            special_char++;
        }
    }

    if (upper_case == 0 && lower_case == 0) {
        printf("Password must contain at least one uppercase letter and one lowercase letter.\n");
        return 1;
    }

    if (digit == 0) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    if (special_char == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}