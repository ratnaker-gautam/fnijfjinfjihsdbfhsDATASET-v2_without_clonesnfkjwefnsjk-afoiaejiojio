//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define LENGTH 8
#define MIN_LOWER 1
#define MIN_UPPER 1
#define MIN_NUMBER 1
#define MIN_SPECIAL 1

int count_lower(char *password);
int count_upper(char *password);
int count_number(char *password);
int count_special(char *password);

int main() {
    char password[LENGTH];
    printf("Enter a password: ");
    fgets(password, LENGTH, stdin);
    int lower = count_lower(password);
    int upper = count_upper(password);
    int number = count_number(password);
    int special = count_special(password);

    int total = lower + upper + number + special;
    int strength = 0;

    if (total > 0) {
        strength = (int) (100.0 * total / LENGTH);
    }

    printf("Password strength: %d%%\n", strength);

    return 0;
}

int count_lower(char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            count++;
        }
    }
    return count;
}

int count_upper(char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            count++;
        }
    }
    return count;
}

int count_number(char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            count++;
        }
    }
    return count;
}

int count_special(char *password) {
    int count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            count++;
        }
    }
    return count;
}