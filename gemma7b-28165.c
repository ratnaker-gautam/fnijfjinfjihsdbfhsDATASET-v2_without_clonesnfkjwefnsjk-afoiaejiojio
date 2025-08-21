//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int line_number = 1;
    int character_position = 0;
    int indent_level = 0;
    int previous_indent_level = -1;

    printf("Welcome to the C HTML Beautifier!\n");
    printf("Please paste your C HTML code below:\n");

    // Get the C HTML code from the user
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the code line by line
    char *line = strtok(buffer, "\n");
    while (line)
    {
        // Calculate the indent level for the current line
        int current_indent_level = count_indents(line);

        // If the indent level has changed, adjust the previous indent level
        if (current_indent_level != previous_indent_level)
        {
            previous_indent_level = current_indent_level;
            character_position = 0;
        }

        // Print the line with proper indentation
        print_line(line, character_position, indent_level);

        // Move to the next line
        line = strtok(NULL, "\n");
    }

    printf("Thank you for using the C HTML Beautifier!\n");

    return 0;
}

int count_indents(char *line)
{
    int indent_count = 0;
    char *ptr = line;
    while (*ptr == ' ')
    {
        indent_count++;
        ptr++;
    }
    return indent_count;
}

void print_line(char *line, int character_position, int indent_level)
{
    int i;
    for (i = 0; i < character_position; i++)
    {
        printf(" ");
    }

    printf("%s\n", line);

    character_position += strlen(line) + 1;
    indent_level--;
}