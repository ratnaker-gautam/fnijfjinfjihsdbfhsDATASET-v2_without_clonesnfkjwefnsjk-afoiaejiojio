//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define MIN_LOWER 1
#define MIN_UPPER 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1

int is_lower(int c) {
    return (c >= 'a' && c <= 'z');
}

int is_upper(int c) {
    return (c >= 'A' && c <= 'Z');
}

int is_digit(int c) {
    return (c >= '0' && c <= '9');
}

int is_special(int c) {
    return (!is_lower(c) &&!is_upper(c) &&!is_digit(c));
}

int count_chars(char *str, int (*predicate)(int)) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (predicate(str[i])) {
            count++;
        }
    }
    return count;
}

int count_lower(char *str) {
    return count_chars(str, is_lower);
}

int count_upper(char *str) {
    return count_chars(str, is_upper);
}

int count_digit(char *str) {
    return count_chars(str, is_digit);
}

int count_special(char *str) {
    return count_chars(str, is_special);
}

int check_password_strength(char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }
    int lower = count_lower(password);
    int upper = count_upper(password);
    int digit = count_digit(password);
    int special = count_special(password);
    if (lower < MIN_LOWER || upper < MIN_UPPER || digit < MIN_DIGIT || special < MIN_SPECIAL) {
        return 0;
    }
    return 1;
}

int main() {
    char password[MAX_LENGTH + 1];
    srand(time(NULL));
    for (int i = 0; i < MAX_LENGTH; i++) {
        password[i] = rand() % 26 + 'a';
    }
    password[MAX_LENGTH] = '\0';
    int strength = check_password_strength(password);
    if (strength) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}