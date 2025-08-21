//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH + 1];
    int length, uppercase_count, lowercase_count, digit_count, special_count;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    uppercase_count = 0;
    lowercase_count = 0;
    digit_count = 0;
    special_count = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            digit_count++;
        } else {
            special_count++;
        }
    }

    int score = 0;
    if (length >= 8) {
        score += 1;
    }
    if (uppercase_count > 0) {
        score += 1;
    }
    if (lowercase_count > 0) {
        score += 1;
    }
    if (digit_count > 0) {
        score += 1;
    }
    if (special_count > 0) {
        score += 1;
    }

    switch (score) {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Fair\n");
            break;
        case 2:
            printf("Good\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very Strong\n");
            break;
        case 5:
            printf("Excellent\n");
            break;
    }

    return 0;
}