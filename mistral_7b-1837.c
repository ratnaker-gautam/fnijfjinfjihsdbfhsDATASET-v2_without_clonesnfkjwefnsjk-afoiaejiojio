//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_TRIES 3
#define LOW_SCORE 50
#define HIGH_SCORE 100

typedef struct {
    int length;
    int uppercase;
    int lowercase;
    int digits;
    int special_chars;
} PasswordStats;

int get_ascii_value(char c) {
    if (isdigit(c))
        return c - '0';
    if (isalpha(c))
        return isupper(c) ? (int)c - 64 : (int)c;
    else
        return (int)c;
}

int check_password_strength(char *password) {
    PasswordStats stats;
    int score = 0;
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        printf("Password is too short!\n");
        return 0;
    }

    stats.length = length;
    stats.uppercase = 0;
    stats.lowercase = 0;
    stats.digits = 0;
    stats.special_chars = 0;

    for (int i = 0; password[i]; i++) {
        char c = password[i];
        int ascii_value = get_ascii_value(c);

        if (isupper(c))
            stats.uppercase++;
        else if (islower(c))
            stats.lowercase++;
        else if (isdigit(c))
            stats.digits++;
        else
            stats.special_chars++;

        score += pow(2, (float)(ascii_value / 96.0)) * (length - i) / length;
    }

    score += stats.uppercase * 5;
    score += stats.lowercase * 5;
    score += stats.digits * 5;
    score += stats.special_chars * 5;

    printf("Password length: %d\n", stats.length);
    printf("Uppercase: %d\n", stats.uppercase);
    printf("Lowercase: %d\n", stats.lowercase);
    printf("Digits: %d\n", stats.digits);
    printf("Special characters: %d\n", stats.special_chars);
    printf("Strength score: %d\n", score);

    return score;
}

int main() {
    char password[128];
    int tries = 0;
    int strength;

    printf("Enter a password (minimum 8 characters): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    while (tries < MAX_TRIES) {
        strength = check_password_strength(password);

        if (strength >= LOW_SCORE) {
            printf("Password is strong enough!\n");
            break;
        }

        printf("Password is weak. Try again.\n");
        printf("Enter a new password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';
        tries++;
    }

    if (tries >= MAX_TRIES) {
        printf("Maximum number of tries exceeded.\n");
        return 1;
    }

    return 0;
}