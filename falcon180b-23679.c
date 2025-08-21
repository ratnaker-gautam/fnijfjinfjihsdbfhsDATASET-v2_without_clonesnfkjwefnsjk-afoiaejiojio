//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8
#define NUM_CHARS 4
#define SPEC_CHARS 4
#define LOWER_CASE 4
#define UPPER_CASE 4
#define DIGITS 4
#define TOTAL_POINTS 20

int check_password(char *password) {
    int length = strlen(password);
    int num_chars = 0, num_spec_chars = 0, num_lower_case = 0, num_upper_case = 0, num_digits = 0;
    int points = 0;

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            num_chars++;
        }
        else if (isdigit(password[i])) {
            num_digits++;
        }
        else if (isupper(password[i])) {
            num_upper_case++;
        }
        else if (islower(password[i])) {
            num_lower_case++;
        }
        else {
            num_spec_chars++;
        }
    }

    if (num_lower_case < LOWER_CASE || num_upper_case < UPPER_CASE || num_digits < DIGITS || num_spec_chars < SPEC_CHARS) {
        printf("Password must contain at least %d lowercase letters, %d uppercase letters, %d digits, and %d special characters.\n", LOWER_CASE, UPPER_CASE, DIGITS, SPEC_CHARS);
        return 0;
    }

    points += num_chars * 2;
    points += num_spec_chars * 3;
    points += num_digits * 4;
    points += num_lower_case * 5;
    points += num_upper_case * 6;

    if (points >= TOTAL_POINTS) {
        printf("Strong password.\n");
    }
    else {
        printf("Weak password.\n");
    }

    return points;
}

int main() {
    char password[MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    int score = check_password(password);

    return 0;
}