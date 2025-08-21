//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWD_LENGTH 128

int main()
{
    char password[MAX_PASSWD_LENGTH];
    int password_length;
    int strength = 0;

    printf("Enter a post-apocalyptic password: ");
    scanf("%s", password);
    password_length = strlen(password);

    // Check for minimum password length
    if (password_length < 8)
    {
        strength = strength - 1;
        printf("Error: Password too short. Minimum 8 characters required.\n");
    }

    // Check for uppercase letter
    if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') ||
       strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') ||
       strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') ||
       strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') ||
       strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') ||
       strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') ||
       strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') ||
       strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') ||
       strchr(password, 'Y') || strchr(password, 'Z'))
    {
        strength = strength - 1;
        printf("Error: Password lacks uppercase letter.\n");
    }

    // Check for lowercase letter
    if (strchr(password, 'a') || strchr(password, 'b') || strchr(password, 'c') ||
       strchr(password, 'd') || strchr(password, 'e') || strchr(password, 'f') ||
       strchr(password, 'g') || strchr(password, 'h') || strchr(password, 'i') ||
       strchr(password, 'j') || strchr(password, 'k') || strchr(password, 'l') ||
       strchr(password, 'm') || strchr(password, 'n') || strchr(password, 'o') ||
       strchr(password, 'p') || strchr(password, 'q') || strchr(password, 'r') ||
       strchr(password, 's') || strchr(password, 't') || strchr(password, 'u') ||
       strchr(password, 'v') || strchr(password, 'w') || strchr(password, 'x') ||
       strchr(password, 'y') || strchr(password, 'z'))
    {
        strength = strength - 1;
        printf("Error: Password lacks lowercase letter.\n");
    }

    // Check for number
    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
       strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
       strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
       strchr(password, '9'))
    {
        strength = strength - 1;
        printf("Error: Password lacks number.\n");
    }

    // Check for symbol
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') ||
       strchr(password, '(') || strchr(password, ')') || strchr(password, '*') ||
       strchr(password, '+') || strchr(password, '-') || strchr(password, '.') ||
       strchr(password, '/') || strchr(password, '`') || strchr(password, '|') ||
       strchr(password, '~'))
    {
        strength = strength - 1;
        printf("Error: Password lacks symbol.\n");
    }

    // Calculate strength percentage
    strength = strength * 100 / MAX_PASSWD_LENGTH;

    // Print strength
    printf("Your password strength is: %d%%", strength);

    return 0;
}