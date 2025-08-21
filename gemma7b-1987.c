//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

int main()
{
    char name[MAX_NAME_LENGTH];
    int name_length;

    printf("Enter your name: ");
    name_length = getline(name, MAX_NAME_LENGTH, stdin);

    // Sanitize the user input
    name_length = sanitize_name(name, name_length);

    // Print the sanitized name
    printf("Your sanitized name is: %s", name);

    return 0;
}

int sanitize_name(char *name, int name_length)
{
    // Remove leading and trailing whitespace
    name_length = remove_whitespace(name, name_length);

    // Convert to lowercase
    name_length = to_lowercase(name, name_length);

    // Remove special characters
    name_length = remove_special_characters(name, name_length);

    return name_length;
}

int remove_whitespace(char *name, int name_length)
{
    int i = 0;

    for (i = 0; i < name_length; i++)
    {
        if (name[i] == ' ' || name[i] == '\n' || name[i] == '\t')
        {
            name[i] = '\0';
            name_length--;
        }
    }

    return name_length;
}

int to_lowercase(char *name, int name_length)
{
    int i = 0;

    for (i = 0; i < name_length; i++)
    {
        if (name[i] >= 'A' && name[i] <= 'Z')
        {
            name[i] += 32;
        }
    }

    return name_length;
}

int remove_special_characters(char *name, int name_length)
{
    int i = 0;

    for (i = 0; i < name_length; i++)
    {
        if (name[i] < 'a' || name[i] > 'z')
        {
            name[i] = '\0';
            name_length--;
        }
    }

    return name_length;
}