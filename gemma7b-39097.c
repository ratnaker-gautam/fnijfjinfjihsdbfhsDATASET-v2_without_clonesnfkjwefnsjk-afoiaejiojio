//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int password_length;
    int strength = 0;

    printf("Enter a password: ");
    scanf("%s", passwd);
    password_length = strlen(passwd);

    // Check password length
    if (password_length < 8)
    {
        strength -= 1;
    }

    // Check for upper case letter
    if (strchr(passwd, 'A') || strchr(passwd, 'B') || strchr(passwd, 'C') || strchr(passwd, 'D') || strchr(passwd, 'E') || strchr(passwd, 'F') || strchr(passwd, 'G') || strchr(passwd, 'H') || strchr(passwd, 'I') || strchr(passwd, 'J') || strchr(passwd, 'K') || strchr(passwd, 'L') || strchr(passwd, 'M') || strchr(passwd, 'N') || strchr(passwd, 'O') || strchr(passwd, 'P') || strchr(passwd, 'Q') || strchr(passwd, 'R') || strchr(passwd, 'S') || strchr(passwd, 'T') || strchr(passwd, 'U') || strchr(passwd, 'V') || strchr(passwd, 'W') || strchr(passwd, 'X') || strchr(passwd, 'Y') || strchr(passwd, 'Z'))
    {
        strength -= 1;
    }

    // Check for number
    if (strchr(passwd, '0') || strchr(passwd, '1') || strchr(passwd, '2') || strchr(passwd, '3') || strchr(passwd, '4') || strchr(passwd, '5') || strchr(passwd, '6') || strchr(passwd, '7') || strchr(passwd, '8') || strchr(passwd, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (strchr(passwd, '$') || strchr(passwd, '%') || strchr(passwd, '&') || strchr(passwd, '*') || strchr(passwd, '+') || strchr(passwd, '-') || strchr(passwd, ')') || strchr(passwd, '}') || strchr(passwd, '['))
    {
        strength -= 1;
    }

    // Print strength
    switch (strength)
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
            printf("Password strength: Very Strong\n");
            break;
    }

    return 0;
}