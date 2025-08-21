//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32
#define NUM_COMPLEXITY_REQUIREMENTS 3

enum {
    LOWER_CASE = 1 << 0,
    UPPER_CASE = 1 << 1,
    DIGIT = 1 << 2,
    SPECIAL_CHAR = 1 << 3
};

bool is_lower_case(char c)
{
    return (c >= 'a' && c <= 'z');
}

bool is_upper_case(char c)
{
    return (c >= 'A' && c <= 'Z');
}

bool is_digit(char c)
{
    return (c >= '0' && c <= '9');
}

bool is_special_char(char c)
{
    return (!is_lower_case(c) &&!is_upper_case(c) &&!is_digit(c));
}

bool is_complex(char c)
{
    return (is_lower_case(c) || is_upper_case(c) || is_digit(c) || is_special_char(c));
}

bool is_password_complex_enough(char *password, int length)
{
    int num_complex_chars = 0;
    int i;

    for (i = 0; i < length; i++) {
        if (is_complex(password[i])) {
            num_complex_chars++;
        }
    }

    return (num_complex_chars >= NUM_COMPLEXITY_REQUIREMENTS);
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    if (!is_password_complex_enough(password, length)) {
        printf("Password must contain at least %d complex characters (lowercase, uppercase, digit, or special character).\n", NUM_COMPLEXITY_REQUIREMENTS);
        return 1;
    }

    printf("Password is strong enough.\n");
    return 0;
}