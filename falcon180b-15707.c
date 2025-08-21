//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 50
#define MIN_PASSWORD_LENGTH 8
#define MIN_NUM_DIGITS 1
#define MIN_NUM_UPPERCASE 1
#define MIN_NUM_LOWERCASE 1
#define MIN_NUM_SPECIAL 1

int is_valid_password(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int num_digits = 0;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_special = 0;

    if (length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        } else if (isupper(password[i])) {
            num_uppercase++;
        } else if (islower(password[i])) {
            num_lowercase++;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '?') {
            num_special++;
        }
    }

    return (num_digits >= MIN_NUM_DIGITS && num_uppercase >= MIN_NUM_UPPERCASE && num_lowercase >= MIN_NUM_LOWERCASE && num_special >= MIN_NUM_SPECIAL);
}