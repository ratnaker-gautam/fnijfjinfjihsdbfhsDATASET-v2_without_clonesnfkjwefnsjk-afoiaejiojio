//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character from input

    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int digits = 0;
    int special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(c)) {
            digits = 1;
        } else if (!isalnum(c)) {
            special = 1;
        }
    }

    int score = 0;
    if (length >= 8) {
        score += 1;
    }
    if (uppercase) {
        score += 1;
    }
    if (lowercase) {
        score += 1;
    }
    if (digits) {
        score += 1;
    }
    if (special) {
        score += 1;
    }

    printf("Password strength: %d/%d\n", score, 5);

    return 0;
}