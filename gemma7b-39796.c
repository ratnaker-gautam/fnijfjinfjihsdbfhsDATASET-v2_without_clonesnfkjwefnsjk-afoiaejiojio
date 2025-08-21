//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char password[256];
    int strength = 0;
    int i = 0;
    int min_length = 8;

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < min_length)
    {
        printf("Error: Password must be at least %d characters long.\n", min_length);
        return 1;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
            strength++;
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (islower(password[i]))
            strength++;
    }

    // Check for number
    for (i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
            strength++;
    }

    // Check for special character
    for (i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
            strength++;
    }

    // Calculate strength percentage
    strength = strength * 100 / min_length;

    // Print strength
    printf("Password strength: %d%%", strength);

    return 0;
}