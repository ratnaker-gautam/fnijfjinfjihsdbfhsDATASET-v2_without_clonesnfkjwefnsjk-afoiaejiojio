//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];
    int strength = 0;

    printf("Enter your password: ");
    fgets(pass, MAX_PASS_LEN, stdin);

    // Check password length
    if (strlen(pass) < 8)
    {
        strength -= 1;
    }

    // Check for uppercase letter
    if (!strchr(pass, 'A'))
    {
        strength -= 1;
    }

    // Check for lowercase letter
    if (!strchr(pass, 'a'))
    {
        strength -= 1;
    }

    // Check for number
    if (!strchr(pass, '0') || !strchr(pass, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (!strchr(pass, '!'))
    {
        strength -= 1;
    }

    // Calculate strength percentage
    strength = (strength / 5) * 100;

    // Print strength
    printf("Password strength: %d%%", strength);

    return 0;
}