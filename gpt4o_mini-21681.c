//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100
#define NUM_CHECKS 4

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int strength;
} PasswordCheck;

void *checkLength(void *arg) {
    PasswordCheck *pwc = (PasswordCheck *)arg;
    if (strlen(pwc->password) < 8) {
        printf("Password too short. Minimum of 8 characters required.\n");
        pwc->strength = 0;
    } else {
        return (void *)1; // length check passed
    }
    return NULL;
}

void *checkComplexity(void *arg) {
    PasswordCheck *pwc = (PasswordCheck *)arg;
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    
    for (int i = 0; i < strlen(pwc->password); i++) {
        if (isupper(pwc->password[i])) hasUpper = true;
        else if (islower(pwc->password[i])) hasLower = true;
        else if (isdigit(pwc->password[i])) hasDigit = true;
        else hasSpecial = true; // any non-alphanumeric character
    }
    
    if (!hasUpper || !hasLower || !hasDigit || !hasSpecial) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        pwc->strength = 0;
    } else {
        return (void *)1; // complexity check passed
    }
    return NULL;
}

void *checkCommon(void *arg) {
    PasswordCheck *pwc = (PasswordCheck *)arg;
    const char *commonPasswords[] = {"password", "123456", "letmein", "qwerty", "abc123"};
    for (int i = 0; i < 5; i++) {
        if (strcmp(pwc->password, commonPasswords[i]) == 0) {
            printf("Password is too common. Choose a more unique password.\n");
            pwc->strength = 0;
            return NULL;
        }
    }
    return (void *)1; // common password check passed
}

void *checkRepetitions(void *arg) {
    PasswordCheck *pwc = (PasswordCheck *)arg;
    int count = 0, maxCount = 0;
    char lastChar = '\0';

    for (int i = 0; i < strlen(pwc->password); i++) {
        if (pwc->password[i] == lastChar) {
            count++;
            if (count > 2) { // More than 2 repetitions
                printf("Password has too many repeated characters.\n");
                pwc->strength = 0;
                return NULL;
            }
        } else {
            count = 1; // reset count
            lastChar = pwc->password[i];
        }
    }
    return (void *)1; // repetition check passed
}

int main() {
    PasswordCheck pwc;
    pthread_t threads[NUM_CHECKS];
    pwc.strength = 1; // Initialize strength as valid

    printf("Enter a password to check its strength: ");
    fgets(pwc.password, MAX_PASSWORD_LENGTH, stdin);
    pwc.password[strcspn(pwc.password, "\n")] = 0; // Remove newline character

    // Create threads for each strength check
    pthread_create(&threads[0], NULL, checkLength, (void *)&pwc);
    pthread_create(&threads[1], NULL, checkComplexity, (void *)&pwc);
    pthread_create(&threads[2], NULL, checkCommon, (void *)&pwc);
    pthread_create(&threads[3], NULL, checkRepetitions, (void *)&pwc);

    // Wait for all threads to finish
    for (int i = 0; i < NUM_CHECKS; i++) {
        void *result;
        pthread_join(threads[i], &result);
    }

    if (pwc.strength) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}