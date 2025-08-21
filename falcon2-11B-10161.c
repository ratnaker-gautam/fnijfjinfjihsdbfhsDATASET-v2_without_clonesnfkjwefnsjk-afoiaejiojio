//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: active
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check if the password is strong enough
int isStrongPassword(char *password)
{
    // Minimum length of the password
    int minLength = 8;

    // Upper and lowercase characters
    char upperCase = 'A' - 'a';
    char lowerCase = 'a' - 'A';

    // Special characters
    char specialChar = '!';

    // Count of each character type
    int upperCount = 0;
    int lowerCount = 0;
    int specialCount = 0;
    int digitCount = 0;

    // Loop through each character of the password
    for (int i = 0; password[i]!= '\0'; i++)
    {
        // Check if the character is a digit
        if (isdigit(password[i]))
            digitCount++;

        // Check if the character is an upper case letter
        if (password[i] >= upperCase && password[i] <= (upperCase + 26))
            upperCount++;

        // Check if the character is a lower case letter
        if (password[i] >= lowerCase && password[i] <= (lowerCase + 26))
            lowerCount++;

        // Check if the character is a special character
        if (password[i] == specialChar)
            specialCount++;
    }

    // Check if the password has at least one of each character type
    if (upperCount == 0 || lowerCount == 0 || digitCount == 0 || specialCount == 0)
        return 0;

    // Check if the password is at least 8 characters long
    if (strlen(password) < minLength)
        return 0;

    // Check if the password has at least one uppercase letter, one lowercase letter, one digit, and one special character
    if (upperCount == 0 || lowerCount == 0 || digitCount == 0 || specialCount == 0)
        return 0;

    return 1;
}

int main()
{
    char password[100];

    // Get the password from the user
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the password
    password[strcspn(password, "\n")] = '\0';

    // Check if the password is strong enough
    if (isStrongPassword(password))
        printf("Your password is strong enough.\n");
    else
        printf("Your password is not strong enough.\n");

    return 0;
}