//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from the end of the password
    password[strcspn(password, "\n")] = '\0';

    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int numbers = 0;
    int symbols = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (c >= 'a' && c <= 'z') {
                lowercase = 1;
            } else if (c >= 'A' && c <= 'Z') {
                uppercase = 1;
            }
        } else if (isdigit(c)) {
            numbers = 1;
        } else {
            symbols = 1;
        }
    }

    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (uppercase && lowercase) {
        strength++;
    } else if (uppercase || lowercase) {
        strength++;
    }
    if (numbers) {
        strength++;
    }
    if (symbols) {
        strength++;
    }

    printf("Password strength: ");
    for (int i = 0; i < strength; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}