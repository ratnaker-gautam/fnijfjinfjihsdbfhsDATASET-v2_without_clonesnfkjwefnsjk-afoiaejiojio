//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 8
#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 20
#define PASSWORD_LOWER "abcdefghijklmnopqrstuvwxyz"
#define PASSWORD_UPPER "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define PASSWORD_NUMERIC "0123456789"
#define PASSWORD_SPECIAL "!@#$%^&*()_+-=[]{}\\|;':\",./<>?"

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    int length, count;
    int lower_count = 0, upper_count = 0, numeric_count = 0, special_count = 0;
    int complexity = 0;
    int i;

    printf("Enter password: ");
    fgets(password, PASSWORD_MAX_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH) {
        printf("Password must be at least %d characters long.\n", PASSWORD_MIN_LENGTH);
        return 1;
    }

    for (i = 0; i < length; i++) {
        if (isalnum(password[i])) {
            if (isupper(password[i])) {
                upper_count++;
            } else if (islower(password[i])) {
                lower_count++;
            } else if (isdigit(password[i])) {
                numeric_count++;
            } else {
                special_count++;
            }
            complexity++;
        }
    }

    if (lower_count == 0 || upper_count == 0 || numeric_count == 0 || special_count == 0) {
        printf("Password must contain at least one lowercase letter, one uppercase letter, one number, and one special character.\n");
        return 1;
    }

    if (complexity < 4) {
        printf("Password must have at least 4 different types of characters.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}