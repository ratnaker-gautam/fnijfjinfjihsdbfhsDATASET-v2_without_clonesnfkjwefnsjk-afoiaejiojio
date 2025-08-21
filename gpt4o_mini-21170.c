//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define CHAR_TYPES 4

typedef struct PasswordCriteria {
    int length_check;
    int upper_check;
    int lower_check;
    int digit_check;
    int special_check;
} PasswordCriteria;

void initializeCriteria(PasswordCriteria *criteria) {
    criteria->length_check = 0;
    criteria->upper_check = 0;
    criteria->lower_check = 0;
    criteria->digit_check = 0;
    criteria->special_check = 0;
}

int isSpecialCharacter(char c) {
    return !(isalnum(c) || isspace(c));
}

void evaluatePassword(PasswordCriteria *criteria, const char *password) {
    size_t len = strlen(password);

    // Length check
    if (len >= MIN_PASSWORD_LENGTH) {
        criteria->length_check = 1;
    }
    
    // Character type checks
    for (size_t i = 0; i < len; i++) {
        if (isupper(password[i])) {
            criteria->upper_check = 1;
        } else if (islower(password[i])) {
            criteria->lower_check = 1;
        } else if (isdigit(password[i])) {
            criteria->digit_check = 1;
        } else if (isSpecialCharacter(password[i])) {
            criteria->special_check = 1;
        }
    }
}

void displayPasswordStrength(const PasswordCriteria *criteria) {
    int score = criteria->length_check + criteria->upper_check + 
                criteria->lower_check + criteria->digit_check + 
                criteria->special_check;

    printf("Password Strength Evaluation:\n");
    printf("Length Requirement Met: %s\n", criteria->length_check ? "Yes" : "No");
    printf("Uppercase Letter Present: %s\n", criteria->upper_check ? "Yes" : "No");
    printf("Lowercase Letter Present: %s\n", criteria->lower_check ? "Yes" : "No");
    printf("Digit Present: %s\n", criteria->digit_check ? "Yes" : "No");
    printf("Special Character Present: %s\n", criteria->special_check ? "Yes" : "No");

    if (score == CHAR_TYPES) {
        printf("Password Strength: Strong\n");
    } else if (score == CHAR_TYPES - 1) {
        printf("Password Strength: Moderate\n");
    } else {
        printf("Password Strength: Weak\n");
    }
}

void collectPassword(char *password) {
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    PasswordCriteria criteria;
    initializeCriteria(&criteria);
    
    collectPassword(password);
    evaluatePassword(&criteria, password);
    displayPasswordStrength(&criteria);

    return 0;
}