//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

int main()
{
    char name[MAX_NAME_LENGTH] = "";
    int name_length = 0;

    printf("Enter your name: ");

    // Get the user's input
    name_length = get_user_input(name, MAX_NAME_LENGTH);

    // Sanitize the user's input
    sanitize_name(name, name_length);

    // Print the sanitized name
    printf("Your sanitized name is: %s", name);

    return 0;
}

int get_user_input(char *buffer, int size)
{
    int i = 0;

    // Loop until the user enters a valid name or reaches the maximum length
    while (i < size && !feof(stdin))
    {
        buffer[i] = fgetc(stdin);

        // Check if the character is valid
        if (buffer[i] >= 'a' && buffer[i] <= 'z')
        {
            i++;
        }
    }

    return i;
}

void sanitize_name(char *name, int name_length)
{
    int i = 0;

    // Loop through the user's name and remove all invalid characters
    for (i = 0; i < name_length; i++)
    {
        // Remove punctuation and uppercase letters
        if (name[i] >= '!' && name[i] <= '/')
        {
            name[i] = '\0';
        }
        else if (name[i] >= 'A' && name[i] <= 'Z')
        {
            name[i] = name[i] - 32;
        }
    }
}