//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Declare the beautify function
void beautify(char *html);

// Define the main function
int main()
{
    // Read the HTML code from the standard input
    char *html = malloc(MAX_LINE_LENGTH);
    while (fgets(html, MAX_LINE_LENGTH, stdin) != NULL)
    {
        // Beautify the HTML code and print it to the standard output
        beautify(html);
        printf("%s", html);
    }

    // Free the memory allocated for the HTML code
    free(html);

    return 0;
}

// Define the beautify function
void beautify(char *html)
{
    // Trim the leading and trailing whitespace from the HTML code
    trim(html);

    // Add a newline character to the end of the HTML code
    strcat(html, "\n");

    // Replace all the multiple whitespace characters with a single whitespace character
    replace_multiple_whitespace(html);

    // Indent the HTML code
    indent(html);
}

// Define the trim function
void trim(char *str)
{
    // Trim the leading whitespace from the string
    while (*str != '\0' && isspace(*str))
    {
        str++;
    }

    // Trim the trailing whitespace from the string
    int len = strlen(str);
    while (len > 0 && isspace(str[len - 1]))
    {
        len--;
    }

    // Terminate the string
    str[len] = '\0';
}

// Define the replace_multiple_whitespace function
void replace_multiple_whitespace(char *str)
{
    // Iterate over the string
    int i = 0;
    while (str[i] != '\0')
    {
        // If the current character is a whitespace character and the next character is also a whitespace character, then delete the current character
        if (isspace(str[i]) && isspace(str[i + 1]))
        {
            strcpy(&str[i], &str[i + 1]);
        }
        else
        {
            i++;
        }
    }
}

// Define the indent function
void indent(char *html)
{
    // The current indentation level
    int indent_level = 0;

    // The current line of HTML code
    char *line = html;

    // Iterate over each line of HTML code
    while (*line != '\0')
    {
        // Find the end of the current line
        char *end_of_line = strchr(line, '\n');
        if (end_of_line == NULL)
        {
            end_of_line = strchr(line, '\0');
        }

        // Indent the current line
        for (int i = 0; i < indent_level; i++)
        {
            printf("    ");
        }

        // Print the current line
        printf("%.*s", end_of_line - line, line);

        // Move to the next line
        line = end_of_line + 1;

        // Increment the indentation level if the current line is an opening tag
        if (strncmp(line, "<", 1) == 0 && strncmp(line, "<!--", 4) != 0)
        {
            indent_level++;
        }

        // Decrement the indentation level if the current line is a closing tag
        if (strncmp(line, "</", 2) == 0)
        {
            indent_level--;
        }
    }
}