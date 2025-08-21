//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];
    int password_strength = 0;

    printf("Enter your password: ");
    scanf("%s", password);

    // Check for minimum length
    if (strlen(password) < PASSWORD_MIN_LENGTH)
    {
        printf("Error: Password must be at least %d characters long.\n", PASSWORD_MIN_LENGTH);
        return 1;
    }

    // Check for uppercase letter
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
        password_strength++;
    }

    // Check for lowercase letter
    if (!strchr(password, 'a') && !strchr(password, 'b') && !strchr(password, 'c') &&
       !strchr(password, 'd') && !strchr(password, 'e') && !strchr(password, 'f') &&
       !strchr(password, 'g') && !strchr(password, 'h') && !strchr(password, 'i') &&
       !strchr(password, 'j') && !strchr(password, 'k') && !strchr(password, 'l') &&
       !strchr(password, 'm') && !strchr(password, 'n') && !strchr(password, 'o') &&
       !strchr(password, 'p') && !strchr(password, 'q') && !strchr(password, 'r') &&
       !strchr(password, 's') && !strchr(password, 't') && !strchr(password, 'u') &&
       !strchr(password, 'v') && !strchr(password, 'w') && !strchr(password, 'x') &&
       !strchr(password, 'y') && !strchr(password, 'z'))
    {
        password_strength++;
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
       !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
       !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
       !strchr(password, '9'))
    {
        password_strength++;
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '^') &&
       !strchr(password, '&') && !strchr(password, '*') && !strchr(password, '(') &&
       !strchr(password, ')') && !strchr(password, '_') && !strchr(password, '+'))
    {
        password_strength++;
    }

    // Calculate password strength
    switch (password_strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Very strong\n");
            break;
    }

    return 0;
}