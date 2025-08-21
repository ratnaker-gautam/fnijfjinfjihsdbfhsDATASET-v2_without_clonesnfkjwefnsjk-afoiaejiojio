//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 256

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength = 0;

    printf("Enter your post-apocalyptic passphrase: ");
    scanf("%s", password);
    password_length = strlen(password);

    // Check for minimum password length
    if (password_length < 8)
    {
        printf("Error: Passphrase must be at least 8 characters long.\n");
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
        printf("Error: Passphrase must contain an uppercase letter.\n");
        return 1;
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        printf("Error: Passphrase must contain a number.\n");
        return 1;
    }

    // Calculate strength
    strength = (password_length * 2) + (strchr(password, '!') ? 1 : 0) +
        (strchr(password, '$') ? 1 : 0) + (strchr(password, '%') ? 1 : 0) +
        (strchr(password, '&') ? 1 : 0) + (strchr(password, '(') ? 1 : 0) +
        (strchr(password, ')') ? 1 : 0) + (strchr(password, '-') ? 1 : 0) +
        (strchr(password, '_') ? 1 : 0) + (strchr(password, '+') ? 1 : 0) +
        (strchr(password, '=') ? 1 : 0) + (strchr(password, '?') ? 1 : 0) +
        (strchr(password, '"') ? 1 : 0) + (strchr(password, '\'') ? 1 : 0) +
        (strchr(password, '\\') ? 1 : 0) + (strchr(password, '/') ? 1 : 0);

    // Print strength
    printf("Passphrase strength: %d out of 100\n", strength);

    return 0;
}