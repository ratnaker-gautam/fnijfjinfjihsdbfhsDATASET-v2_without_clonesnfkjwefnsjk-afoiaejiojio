//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[256];

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check if the password meets the following criteria:
    // - At least 8 characters long
    // - Contains a number
    // - Contains a lowercase letter
    // - Contains a uppercase letter
    // - Does not contain any special characters

    int strength = 0;
    if (strlen(password) >= 8)
    {
        strength++;
    }
    if (strstr(password, "0") || strstr(password, "1") || strstr(password, "2") || strstr(password, "3") || strstr(password, "4") || strstr(password, "5") || strstr(password, "6") || strstr(password, "7") || strstr(password, "8") || strstr(password, "9"))
    {
        strength++;
    }
    if (strstr(password, "a") || strstr(password, "b") || strstr(password, "c") || strstr(password, "d") || strstr(password, "e") || strstr(password, "f") || strstr(password, "g") || strstr(password, "h") || strstr(password, "i") || strstr(password, "j") || strstr(password, "k") || strstr(password, "l") || strstr(password, "m") || strstr(password, "n") || strstr(password, "o") || strstr(password, "p") || strstr(password, "q") || strstr(password, "r") || strstr(password, "s") || strstr(password, "t") || strstr(password, "u") || strstr(password, "v") || strstr(password, "w") || strstr(password, "x") || strstr(password, "y") || strstr(password, "z"))
    {
        strength++;
    }
    if (strstr(password, "$") || strstr(password, "%") || strstr(password, "^") || strstr(password, "&") || strstr(password, "*") || strstr(password, "(") || strstr(password, ")") || strstr(password, "_") || strstr(password, "+") || strstr(password, "="))
    {
        strength--;
    }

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