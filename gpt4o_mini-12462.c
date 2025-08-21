//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef struct {
    int length;
    int upper;
    int lower;
    int digits;
    int special;
} PasswordCriteria;

void initializeCriteria(PasswordCriteria* criteria) {
    criteria->length = 0;
    criteria->upper = 0;
    criteria->lower = 0;
    criteria->digits = 0;
    criteria->special = 0;
}

void analyzePassword(const char* password, PasswordCriteria* criteria) {
    criteria->length = strlen(password);
    for (int i = 0; i < criteria->length; i++) {
        if (isupper(password[i])) {
            criteria->upper++;
        } else if (islower(password[i])) {
            criteria->lower++;
        } else if (isdigit(password[i])) {
            criteria->digits++;
        } else {
            criteria->special++;
        }
    }
}

int isPasswordStrong(const PasswordCriteria* criteria) {
    // Check for minimum length and diversity of character types
    if (criteria->length < MIN_LENGTH || criteria->length > MAX_LENGTH) {
        return 0; // Not strong
    }
    
    if (criteria->upper == 0 || criteria->lower == 0 || criteria->digits == 0 || criteria->special == 0) {
        return 0; // Not strong
    }
    
    return 1; // Strong password
}

void printPasswordStrength(int strength) {
    if (strength) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak! Please follow these criteria:\n");
        printf("1. Minimum length of %d characters.\n", MIN_LENGTH);
        printf("2. Must contain at least one uppercase letter.\n");
        printf("3. Must contain at least one lowercase letter.\n");
        printf("4. Must contain at least one digit.\n");
        printf("5. Must contain at least one special character.\n");
    }
}

void getPassword(char* password, size_t length) {
    printf("Enter your password: ");
    fgets(password, length, stdin);
    
    // Remove newline character at the end
    password[strcspn(password, "\n")] = 0;
}

int main() {
    char password[256];
    PasswordCriteria criteria;

    initializeCriteria(&criteria);
    getPassword(password, sizeof(password));

    analyzePassword(password, &criteria);

    int strength = isPasswordStrong(&criteria);
    printPasswordStrength(strength);

    return 0;
}