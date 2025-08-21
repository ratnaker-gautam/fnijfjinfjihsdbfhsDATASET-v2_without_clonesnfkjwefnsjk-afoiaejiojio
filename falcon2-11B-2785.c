//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char password[100];
    int minLength = 8;
    int minUpperCase = 1;
    int minLowerCase = 1;
    int minSpecialChar = 1;
    int minDigit = 1;
    int countUpperCase = 0;
    int countLowerCase = 0;
    int countDigit = 0;
    int countSpecialChar = 0;

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    int length = strlen(password);
    int i;

    for (i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            countUpperCase++;
        else if (islower(password[i]))
            countLowerCase++;
        else if (isdigit(password[i]))
            countDigit++;
        else if (!isalnum(password[i]))
            countSpecialChar++;
    }

    if (length < minLength)
        printf("Password length must be at least %d characters.\n", minLength);
    else if (countUpperCase < minUpperCase)
        printf("Password must contain at least %d uppercase letters.\n", minUpperCase);
    else if (countLowerCase < minLowerCase)
        printf("Password must contain at least %d lowercase letters.\n", minLowerCase);
    else if (countDigit < minDigit)
        printf("Password must contain at least %d digits.\n", minDigit);
    else if (countSpecialChar < minSpecialChar)
        printf("Password must contain at least %d special characters.\n", minSpecialChar);
    else
        printf("Password is strong enough!\n");

    return 0;
}