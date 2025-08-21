//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int is_lowercase(char c)
{
    return (c >= 'a' && c <= 'z');
}

int is_uppercase(char c)
{
    return (c >= 'A' && c <= 'Z');
}

int is_digit(char c)
{
    return (c >= '0' && c <= '9');
}

int is_special(char c)
{
    return (c == '$' || c == '@' || c == '#' || c == '!' || c == '%' || c == '*' || c == '?' || c == '/');
}

int is_valid_password(char *password)
{
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }

    int lowercase = 0, uppercase = 0, digit = 0, special = 0;

    for (int i = 0; i < length; i++) {
        if (is_lowercase(password[i])) {
            lowercase++;
        }
        if (is_uppercase(password[i])) {
            uppercase++;
        }
        if (is_digit(password[i])) {
            digit++;
        }
        if (is_special(password[i])) {
            special++;
        }
    }

    if (lowercase < 1 || uppercase < 1 || digit < 1 || special < 1) {
        return 0;
    }

    return 1;
}

int main()
{
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (is_valid_password(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is invalid.\n");
    }

    return 0;
}