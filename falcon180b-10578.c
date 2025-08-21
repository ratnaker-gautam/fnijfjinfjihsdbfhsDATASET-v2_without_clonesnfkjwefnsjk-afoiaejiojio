//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASS_LENGTH 20
#define MIN_PASS_LENGTH 8
#define MIN_LOWER_CASE_CHARS 1
#define MIN_UPPER_CASE_CHARS 1
#define MIN_NUMERIC_CHARS 1
#define MIN_SPECIAL_CHARS 1

int isPasswordValid(const char *password);

int main(void) {
    char password[MAX_PASS_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASS_LENGTH, stdin);

    if (isPasswordValid(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }

    return 0;
}

int isPasswordValid(const char *password) {
    int length = strlen(password);
    int lowerCaseChars = 0;
    int upperCaseChars = 0;
    int numericChars = 0;
    int specialChars = 0;
    int hasRepeatChars = 0;

    if (length < MIN_PASS_LENGTH || length > MAX_PASS_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; ++i) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isalpha(password[i])) {
                lowerCaseChars += 1;
            } else {
                upperCaseChars += 1;
            }
        } else if (isdigit(c)) {
            numericChars += 1;
        } else if (!isalnum(c)) {
            specialChars += 1;
        }
    }

    if (lowerCaseChars < MIN_LOWER_CASE_CHARS ||
        upperCaseChars < MIN_UPPER_CASE_CHARS ||
        numericChars < MIN_NUMERIC_CHARS ||
        specialChars < MIN_SPECIAL_CHARS) {
        return 0;
    }

    int repeatCount = 0;
    for (int i = 0; i < length - 1; ++i) {
        for (int j = i + 1; j < length; ++j) {
            if (password[i] == password[j]) {
                ++repeatCount;
                break;
            }
        }
    }

    if (repeatCount > 0) {
        return 0;
    }

    return 1;
}