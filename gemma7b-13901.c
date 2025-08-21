//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[255];
    int strength = 0;

    printf("Enter your password: ");
    scanf("%s", password);

    // Check for minimum length of 8 characters
    if (strlen(password) < 8)
    {
        strength = strength - 1;
    }

    // Check for presence of numbers
    if (strstr(password, "0") || strstr(password, "1") || strstr(password, "2") || strstr(password, "3") || strstr(password, "4") || strstr(password, "5") || strstr(password, "6") || strstr(password, "7") || strstr(password, "8") || strstr(password, "9"))
    {
        strength = strength + 1;
    }

    // Check for presence of uppercase letters
    if (strstr(password, "A") || strstr(password, "B") || strstr(password, "C") || strstr(password, "D") || strstr(password, "E") || strstr(password, "F") || strstr(password, "G") || strstr(password, "H") || strstr(password, "I") || strstr(password, "J") || strstr(password, "K") || strstr(password, "L") || strstr(password, "M") || strstr(password, "N") || strstr(password, "O") || strstr(password, "P") || strstr(password, "Q") || strstr(password, "R") || strstr(password, "S") || strstr(password, "T") || strstr(password, "U") || strstr(password, "V") || strstr(password, "W") || strstr(password, "X") || strstr(password, "Y") || strstr(password, "Z"))
    {
        strength = strength + 1;
    }

    // Check for presence of special characters
    if (strstr(password, "$") || strstr(password, "%") || strstr(password, "^") || strstr(password, "&") || strstr(password, "*") || strstr(password, "(") || strstr(password, ")") || strstr(password, "_") || strstr(password, "+") || strstr(password, "="))
    {
        strength = strength + 1;
    }

    // Print strength of password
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
            printf("Password strength: Very strong\n");
            break;
    }

    return 0;
}