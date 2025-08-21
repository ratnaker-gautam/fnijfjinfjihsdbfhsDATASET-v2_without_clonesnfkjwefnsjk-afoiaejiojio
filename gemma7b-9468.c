//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];
    int password_length;
    int strong_password = 0;

    printf("Welcome to the Mighty Password Checker!\n");
    printf("Please enter your desired password:");
    scanf("%s", password);
    password_length = strlen(password);

    // Checking password length
    if (password_length < PASSWORD_MIN_LENGTH)
    {
        printf("Oops! Your password is too short. Please try again.\n");
        return 1;
    }

    // Checking for upper case letter
    if (!strchr(password, 'A') && !strchr(password, 'B') && !strchr(password, 'C') &&
        !strchr(password, 'D') && !strchr(password, 'E') && !strchr(password, 'F') &&
        !strchr(password, 'G') && !strchr(password, 'H') && !strchr(password, 'I') &&
        !strchr(password, 'J') && !strchr(password, 'K') && !strchr(password, 'L') &&
        !strchr(password, 'M') && !strchr(password, 'N') && !strchr(password, 'O') &&
        !strchr(password, 'P') && !strchr(password, 'Q') && !strchr(password, 'R') &&
        !strchr(password, 'S') && !strchr(password, 'T') && !strchr(password, 'U') &&
        !strchr(password, 'V') && !strchr(password, 'W') && !strchr(password, 'X') &&
        !strchr(password, 'Y') && !strchr(password, 'Z'))
    {
        printf("Oops! Your password lacks upper case letters. Please try again.\n");
        return 1;
    }

    // Checking for numbers
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        printf("Oops! Your password lacks numbers. Please try again.\n");
        return 1;
    }

    // Checking for symbols
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') ||
        strchr(password, '*') || strchr(password, '(') || strchr(password, ')') ||
        strchr(password, '+') || strchr(password, ',') || strchr(password, '-') ||
        strchr(password, '/') || strchr(password, ' ') || strchr(password, '~'))
    {
        printf("Oops! Your password contains invalid symbols. Please try again.\n");
        return 1;
    }

    // If all conditions are met, the password is strong
    strong_password = 1;

    // Displaying a congratulatory message
    if (strong_password)
    {
        printf("Congratulations! You have a strong password!\n");
    }

    return 0;
}