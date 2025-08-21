//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8

int main() {
    char password[100];
    int length, i, num_uppercase, num_lowercase, num_digits, num_special_chars;
    char* special_chars = "!@#$%^&*()_+";

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    length = strlen(password);

    num_uppercase = 0;
    num_lowercase = 0;
    num_digits = 0;
    num_special_chars = 0;

    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            num_uppercase++;
        } else if (islower(password[i])) {
            num_lowercase++;
        } else if (isdigit(password[i])) {
            num_digits++;
        } else if (strchr(special_chars, password[i])!= NULL) {
            num_special_chars++;
        }
    }

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
    } else {
        printf("Password strength: ");
        if (num_uppercase > 0 && num_lowercase > 0 && num_digits > 0 && num_special_chars > 0) {
            printf("Very strong\n");
        } else if ((num_uppercase > 0 || num_lowercase > 0) && num_digits > 0 && num_special_chars > 0) {
            printf("Strong\n");
        } else if (num_uppercase > 0 && num_lowercase > 0 && num_digits > 0) {
            printf("Moderate\n");
        } else if (num_uppercase > 0 || num_lowercase > 0) {
            printf("Weak\n");
        } else {
            printf("Very weak\n");
        }
    }

    return 0;
}