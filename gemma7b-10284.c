//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int lineNumber = 1;
    int inComment = 0;
    char previousCharacter = '\0';

    // Read the source code from the user
    printf("Enter source code: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Process the source code line by line
    for (i = 0; buffer[i] != '\0'; i++)
    {
        // Check if the character is a comment or not
        if (buffer[i] == '/' && buffer[i + 1] == '/')
        {
            inComment = 1;
        }
        else if (inComment)
        {
            // If the character is not a comment, end the comment
            if (buffer[i] != '/')
            {
                inComment = 0;
            }
        }
        else
        {
            // Indent the line if it is not the first line
            if (lineNumber > 1)
            {
                printf("\t");
            }

            // Print the character
            printf("%c", buffer[i]);

            // If the character is a newline, increment the line number
            if (buffer[i] == '\n')
            {
                lineNumber++;
            }

            // Remember the previous character for the next line
            previousCharacter = buffer[i];
        }
    }

    // Print the source code with beautification
    printf("\n");
    printf("Beautified source code:\n");
    printf("%s", buffer);

    return 0;
}