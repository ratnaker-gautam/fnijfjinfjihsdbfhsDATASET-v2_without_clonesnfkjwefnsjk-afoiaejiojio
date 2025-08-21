//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASS_LENGTH 255

int main()
{
    char pass[MAX_PASS_LENGTH];
    int pass_len;
    int strength = 0;

    printf("Enter your password: ");
    scanf("%s", pass);
    pass_len = strlen(pass);

    // Check for minimum password length
    if (pass_len < 8)
    {
        printf("Error: Password too short. Minimum 8 characters required.\n");
        return 1;
    }

    // Check for uppercase letter
    if (strchr(pass, 'A') || strchr(pass, 'B') || strchr(pass, 'C') ||
        strchr(pass, 'D') || strchr(pass, 'E') || strchr(pass, 'F') ||
        strchr(pass, 'G') || strchr(pass, 'H') || strchr(pass, 'I') ||
        strchr(pass, 'J') || strchr(pass, 'K') || strchr(pass, 'L') ||
        strchr(pass, 'M') || strchr(pass, 'N') || strchr(pass, 'O') ||
        strchr(pass, 'P') || strchr(pass, 'Q') || strchr(pass, 'R') ||
        strchr(pass, 'S') || strchr(pass, 'T') || strchr(pass, 'U') ||
        strchr(pass, 'V') || strchr(pass, 'W') || strchr(pass, 'X') ||
        strchr(pass, 'Y') || strchr(pass, 'Z'))
    {
        strength++;
    }

    // Check for lowercase letter
    if (strchr(pass, 'a') || strchr(pass, 'b') || strchr(pass, 'c') ||
        strchr(pass, 'd') || strchr(pass, 'e') || strchr(pass, 'f') ||
        strchr(pass, 'g') || strchr(pass, 'h') || strchr(pass, 'i') ||
        strchr(pass, 'j') || strchr(pass, 'k') || strchr(pass, 'l') ||
        strchr(pass, 'm') || strchr(pass, 'n') || strchr(pass, 'o') ||
        strchr(pass, 'p') || strchr(pass, 'q') || strchr(pass, 'r') ||
        strchr(pass, 's') || strchr(pass, 't') || strchr(pass, 'u') ||
        strchr(pass, 'v') || strchr(pass, 'w') || strchr(pass, 'x') ||
        strchr(pass, 'y') || strchr(pass, 'z'))
    {
        strength++;
    }

    // Check for number
    if (strchr(pass, '0') || strchr(pass, '1') || strchr(pass, '2') ||
        strchr(pass, '3') || strchr(pass, '4') || strchr(pass, '5') ||
        strchr(pass, '6') || strchr(pass, '7') || strchr(pass, '8') ||
        strchr(pass, '9'))
    {
        strength++;
    }

    // Check for special character
    if (strchr(pass, '$') || strchr(pass, '%') || strchr(pass, '^') ||
        strchr(pass, '&') || strchr(pass, '*') || strchr(pass, '(') ||
        strchr(pass, ')') || strchr(pass, '_') || strchr(pass, '`') ||
        strchr(pass, '+') || strchr(pass, '='))
    {
        strength++;
    }

    // Print password strength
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