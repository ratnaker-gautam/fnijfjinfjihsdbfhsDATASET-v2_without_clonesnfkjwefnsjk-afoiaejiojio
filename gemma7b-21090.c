//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255

void sanitize_user_input(char *name)
{
    char *p = name;
    char ch;

    // Remove leading and trailing spaces
    while (*p && isspace(*p))
    {
        p++;
    }

    // Convert remaining characters to lowercase and normalize spaces
    while (*p)
    {
        ch = tolower(*p);
        if (isspace(ch))
        {
            *p = ' ';
        }
        else
        {
            *p = ch;
        }
        p++;
    }

    // Ensure the name is within the allowed length
    if (strlen(name) > MAX_NAME_LENGTH)
    {
        name = NULL;
    }
}

int main()
{
    char name[MAX_NAME_LENGTH] = "";

    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);

    sanitize_user_input(name);

    if (name)
    {
        printf("Welcome, %s!", name);
    }
    else
    {
        printf("Error: Invalid name.\n");
    }

    return 0;
}