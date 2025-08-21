//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char password[100];
    int length = 0;
    int uppercase = 0, lowercase = 0, numbers = 0, symbols = 0;
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, 100, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(c)) {
            numbers = 1;
        } else if (c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '?' || c == '-' || c == '_' || c == '+' || c == '=' || c == '{' || c == '}' || c == '[' || c == ']' || c == '|' || c == '~' || c == '!' || c == '.' || c == ',' || c == ';' || c == ':' || c == '"' || c == '\'') {
            symbols = 1;
        }
    }

    if (length >= 8) {
        strength = 1;
    } else {
        printf("Password must be at least 8 characters long.\n");
    }

    if (uppercase) {
        strength++;
    }

    if (lowercase) {
        strength++;
    }

    if (numbers) {
        strength++;
    }

    if (symbols) {
        strength++;
    }

    switch (strength) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}