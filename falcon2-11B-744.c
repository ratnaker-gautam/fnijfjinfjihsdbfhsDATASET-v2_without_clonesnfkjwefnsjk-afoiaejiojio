//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_SPECIAL 1
#define MIN_UPPER 1
#define MIN_LOWER 1

int main() {
    char password[256];
    bool isStrong = false;
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    bool isWeak = false;
    bool isMedium = false;

    int len = strlen(password);
    int special = 0;
    int uppercase = 0;
    int lowercase = 0;

    for (int i = 0; i < len; i++) {
        if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' ||
            password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '(' ||
            password[i] == ')' || password[i] == '{' || password[i] == '}' || password[i] == '^' ||
            password[i] == '_' || password[i] == '`' || password[i] == '~') {
            special++;
        }

        if (isupper(password[i])) {
            uppercase++;
        }

        if (islower(password[i])) {
            lowercase++;
        }
    }

    if (len < MIN_LENGTH) {
        isWeak = true;
    } else {
        if (special < MIN_SPECIAL) {
            isWeak = true;
        } else {
            if (uppercase < MIN_UPPER || lowercase < MIN_LOWER) {
                isWeak = true;
            } else {
                isStrong = true;
            }
        }
    }

    if (isWeak) {
        printf("Weak\n");
    } else if (isMedium) {
        printf("Medium\n");
    } else {
        printf("Strong\n");
    }

    return 0;
}