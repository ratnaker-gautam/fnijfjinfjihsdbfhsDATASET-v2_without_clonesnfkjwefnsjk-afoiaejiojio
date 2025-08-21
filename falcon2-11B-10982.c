//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char password[100];
    char* password_list[] = {
        "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
        "1", "2", "3", "4", "5", "6", "7", "8", "9", "0",
        "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
        "!", "@", "#", "$", "%", "^", "&", "*", "(", ")", "_", "-", "+", "=", "[", "]", "{", "}", "|", ";", ":", "'", '"', ",", ".", "<", ">", "/", "~"
    };

    printf("Welcome to the post-apocalyptic Password Strength Checker!\n");
    printf("Please enter your password:\n");
    fgets(password, sizeof(password), stdin);

    int password_strength = 0;
    int min_length = 6;
    int max_length = 12;

    if (strlen(password) >= min_length && strlen(password) <= max_length)
    {
        for (int i = 0; i < strlen(password); i++)
        {
            if (isalpha(password[i]) && islower(password[i]))
            {
                password_strength += 1;
            }
            else if (isdigit(password[i]))
            {
                password_strength += 2;
            }
            else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')' || password[i] == '_' || password[i] == '-' || password[i] == '+' || password[i] == '=' || password[i] == '[' || password[i] == ']' || password[i] == '{' || password[i] == '}' || password[i] == '|' || password[i] == ';' || password[i] == ':' || password[i] == "'" || password[i] == '"' || password[i] == ',' || password[i] == '.' || password[i] == '<' || password[i] == '>' || password[i] == '/' || password[i] == '~')
            {
                password_strength += 1;
            }
        }
    }

    printf("\nPassword strength: %d/%d\n", password_strength, max_length);

    if (password_strength >= 6)
    {
        printf("Your password is strong!\n");
    }
    else if (password_strength >= 4)
    {
        printf("Your password is weak!\n");
    }
    else
    {
        printf("Your password is extremely weak!\n");
    }

    return 0;
}