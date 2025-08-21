//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LEN 16
#define MIN_PASSWORD_LEN 6
#define MIN_ALPHANUMERIC 2
#define MIN_SYMBOL 1

void check_password(char* password) {
    int length = strlen(password);
    int alphanumeric = 0;
    int symbol = 0;
    int unique = 1;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (!isalnum(c)) {
            unique = 0;
            break;
        }

        if (isdigit(c)) {
            alphanumeric++;
        } else if (isalpha(c)) {
            alphanumeric++;
        } else if (isalpha(c) || isdigit(c)) {
            symbol++;
        }
    }

    if (length < MIN_PASSWORD_LEN) {
        printf("Password must be at least %d characters long\n", MIN_PASSWORD_LEN);
        return;
    }

    if (alphanumeric < MIN_ALPHANUMERIC) {
        printf("Password must contain at least %d alphanumeric characters\n", MIN_ALPHANUMERIC);
        return;
    }

    if (symbol < MIN_SYMBOL) {
        printf("Password must contain at least %d symbols\n", MIN_SYMBOL);
        return;
    }

    printf("Password strength: %s\n", unique? "Strong" : "Weak");
}

int main() {
    char password[MAX_PASSWORD_LEN];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LEN, stdin);
    password[strcspn(password, "\n")] = '\0';
    check_password(password);
    return 0;
}