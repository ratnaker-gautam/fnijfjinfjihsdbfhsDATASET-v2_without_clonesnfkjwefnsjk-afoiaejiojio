//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LENGTH 255

int main()
{
    char passwd[MAX_PASSWD_LENGTH];
    int i, strength = 0, min_length = 8;

    printf("Enter your password: ");
    fgets(passwd, MAX_PASSWD_LENGTH, stdin);

    // Check for minimum length
    if (strlen(passwd) < min_length)
    {
        printf("Error: Password must be at least %d characters long.\n", min_length);
        exit(1);
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
            strength++;
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'a' && passwd[i] <= 'z')
            strength++;
    }

    // Check for number
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
            strength++;
    }

    // Check for special character
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
            strength++;
    }

    // Calculate strength percentage
    strength = (strength / strlen(passwd)) * 100;

    // Display strength
    printf("Password strength: %d%%", strength);

    return 0;
}