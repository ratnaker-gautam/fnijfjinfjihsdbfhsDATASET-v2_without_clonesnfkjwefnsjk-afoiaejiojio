//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    // Prompt user to enter a password
    printf("Please enter a password: ");
    char password[100];
    fgets(password, sizeof(password), stdin);

    // Remove the newline character
    password[strcspn(password, "\n")] = '\0';

    // Define the rules for a strong password
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int specialChar = 0;
    int len = 0;
    int i;
    for (i = 0; i < strlen(password); i++)
    {
        if (isalpha(password[i]))
        {
            if (isupper(password[i]))
                uppercase++;
            else
                lowercase++;
        }
        else if (isdigit(password[i]))
            digit++;
        else if (isalnum(password[i]))
            specialChar++;
    }
    len = strlen(password);

    // Calculate the strength of the password
    if (len >= 8)
        len++;
    if (lowercase >= 1)
        len++;
    if (uppercase >= 1)
        len++;
    if (digit >= 1)
        len++;
    if (specialChar >= 1)
        len++;
    if (len >= 2)
        len++;

    // Output the strength of the password
    if (len == 1)
        printf("The password is weak.\n");
    else if (len == 2)
        printf("The password is weak.\n");
    else if (len == 3)
        printf("The password is weak.\n");
    else if (len == 4)
        printf("The password is weak.\n");
    else if (len == 5)
        printf("The password is weak.\n");
    else if (len == 6)
        printf("The password is weak.\n");
    else if (len == 7)
        printf("The password is weak.\n");
    else if (len == 8)
        printf("The password is acceptable.\n");
    else if (len == 9)
        printf("The password is good.\n");
    else if (len >= 10)
        printf("The password is strong.\n");
    else
        printf("The password is invalid.\n");

    return 0;
}