//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    int players = 0;
    int scores[10];
    int currentScore = 0;
    int playerScore = 0;
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password:\n");
    fgets(password, sizeof(password), stdin);

    printf("Your password is %s\n", password);

    // Check password length
    if (strlen(password) < 8)
    {
        printf("Password length is too short. Your password is weak.\n");
        playerScore = 1;
    }
    else if (strlen(password) >= 8 && strlen(password) < 16)
    {
        printf("Password length is between 8 and 16 characters. Your password is moderate.\n");
        playerScore = 3;
    }
    else if (strlen(password) >= 16)
    {
        printf("Password length is more than 16 characters. Your password is strong.\n");
        playerScore = 5;
    }

    // Check password complexity
    int lowercaseCount = 0;
    int uppercaseCount = 0;
    int digitCount = 0;
    int specialCharCount = 0;

    for (int i = 0; i < strlen(password); i++)
    {
        if (isalpha(password[i]) && (tolower(password[i]) >= 'a' && tolower(password[i]) <= 'z'))
            lowercaseCount++;

        if (isalpha(password[i]) && (toupper(password[i]) >= 'A' && toupper(password[i]) <= 'Z'))
            uppercaseCount++;

        if (isdigit(password[i]))
            digitCount++;

        if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')' || password[i] == '_' || password[i] == '.' || password[i] == '~')
            specialCharCount++;
    }

    if (lowercaseCount >= 2 && uppercaseCount >= 2 && digitCount >= 2 && specialCharCount >= 1)
    {
        printf("Password complexity is good. Your password is strong.\n");
        playerScore = 10;
    }
    else if (lowercaseCount >= 2 && uppercaseCount >= 2 && digitCount >= 2)
    {
        printf("Password complexity is moderate. Your password is strong.\n");
        playerScore = 7;
    }
    else if (lowercaseCount >= 2 && uppercaseCount >= 2 || lowercaseCount >= 2 && digitCount >= 2)
    {
        printf("Password complexity is moderate. Your password is strong.\n");
        playerScore = 5;
    }
    else if (lowercaseCount >= 2 || uppercaseCount >= 2 || digitCount >= 2)
    {
        printf("Password complexity is weak. Your password is moderate.\n");
        playerScore = 3;
    }
    else
    {
        printf("Password complexity is weak. Your password is weak.\n");
        playerScore = 1;
    }

    // Check password uniqueness
    int uniqueCount = 0;

    for (int i = 0; i < players; i++)
    {
        if (strcmp(password, scores[i]) == 0)
        {
            uniqueCount++;
        }
    }

    if (uniqueCount == 0)
    {
        printf("Password is unique. Your password is strong.\n");
        playerScore = 10;
    }
    else if (uniqueCount >= 1)
    {
        printf("Password is not unique. Your password is moderate.\n");
        playerScore = 7;
    }

    // Display leaderboard
    printf("Leaderboard:\n");
    for (int i = 0; i < players; i++)
    {
        printf("%s - %d\n", scores[i], scores[i]);
    }

    printf("\nYour score is %d\n", playerScore);

    return 0;
}