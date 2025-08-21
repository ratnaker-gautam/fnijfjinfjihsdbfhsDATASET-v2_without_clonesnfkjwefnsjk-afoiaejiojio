//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, 100, stdin);
    password[strcspn(password, "\n")] = '\0';

    int length = strlen(password);
    int minLength = 8;
    int upperCase = 0;
    int lowerCase = 0;
    int digit = 0;
    int specialChar = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            upperCase++;
        } else if (islower(c)) {
            lowerCase++;
        } else if (isdigit(c)) {
            digit++;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '+' || c == ',' || c == '-' || c == '.' || c == '/' || c == '=' || c == '?' || c == '\'' || c == '[' || c == ']' || c == '^' || c == '_' || c == '`' || c == '{' || c == '}' || c == '|' || c == '~') {
            specialChar++;
        }
    }

    if (length < minLength) {
        printf("Password is too short.\n");
        return 1;
    } else if (upperCase == 0) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    } else if (lowerCase == 0) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    } else if (digit == 0) {
        printf("Password must contain at least one digit.\n");
        return 1;
    } else if (specialChar == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}