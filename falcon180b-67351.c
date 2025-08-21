//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH+1] = "";
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special = 0;
    int hasRepeat = 0;
    int hasSequence = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH+1, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            number = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            special = 1;
        }
    }

    for (int i = 0; i < length - 1; i++) {
        if (password[i] == password[i+1]) {
            hasRepeat = 1;
            break;
        }
    }

    for (int i = 0; i < length - 2; i++) {
        if (password[i] == password[i+1] && password[i+1] == password[i+2]) {
            hasSequence = 1;
            break;
        }
    }

    int score = 0;
    if (length >= 8) {
        score++;
    }
    if (uppercase) {
        score++;
    }
    if (lowercase) {
        score++;
    }
    if (number) {
        score++;
    }
    if (special) {
        score++;
    }
    if (!hasRepeat) {
        score++;
    }
    if (!hasSequence) {
        score++;
    }

    printf("Password Strength: ");
    if (score == 0) {
        printf("Very Weak\n");
    } else if (score == 1) {
        printf("Weak\n");
    } else if (score == 2) {
        printf("Moderate\n");
    } else if (score == 3) {
        printf("Strong\n");
    } else {
        printf("Very Strong\n");
    }

    return 0;
}