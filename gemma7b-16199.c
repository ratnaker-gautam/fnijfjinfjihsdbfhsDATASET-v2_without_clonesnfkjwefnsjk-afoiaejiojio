//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 256

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter your password: ");
    scanf("%s", password);

    password_length = strlen(password);

    if (password_length < 8)
    {
        printf("Error: Password must be at least 8 characters long.\n");
        exit(1);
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
        printf("Error: Password must contain an uppercase letter.\n");
        exit(1);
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
        printf("Error: Password must contain a lowercase letter.\n");
        exit(1);
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        printf("Error: Password must contain a number.\n");
        exit(1);
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '&') &&
        !strchr(password, '(') && !strchr(password, ')') && !strchr(password, '*') &&
        !strchr(password, '+') && !strchr(password, '-') && !strchr(password, '/') &&
        !strchr(password, ' ') && !strchr(password, '\t') && !strchr(password, '\n') &&
        !strchr(password, '\r'))
    {
        printf("Error: Password must contain a special character.\n");
        exit(1);
    }

    // Password meets all requirements
    printf("Your password is strong.\n");

    return 0;
}