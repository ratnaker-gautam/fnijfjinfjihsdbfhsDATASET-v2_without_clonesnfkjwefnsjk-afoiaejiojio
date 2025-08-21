//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a C code snippet: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove trailing newline character
    buffer[strcspn(buffer, "\n")] = '\0';

    // Beautify the code
    beautify_c(buffer);

    printf("Beautified C code:\n\n%s", buffer);

    return 0;
}

void beautify_c(char *code)
{
    // Indent blocks
    int i = 0;
    char *block_start = NULL;
    for (i = 0; code[i] != '\0'; i++)
    {
        if (block_start && code[i] == '{' && code[i-1] == '}')
        {
            indent_block(code, block_start, i);
            block_start = NULL;
        }
        else if (block_start == NULL && code[i] == '{' && code[i-1] == ')')
        {
            block_start = code + i;
        }
    }

    // Add braces to unmatched parens
    add_parens(code);

    // Remove unnecessary whitespace
    remove_whitespace(code);
}

void indent_block(char *code, char *block_start, int current_position)
{
    int block_length = current_position - (block_start - code) + 1;
    int i = 0;
    for (i = 0; i < block_length; i++)
    {
        code[block_start - code + i] = ' ';
    }
}

void add_parens(char *code)
{
    int i = 0;
    for (i = 0; code[i] != '\0'; i++)
    {
        if (code[i] == '(')
        {
            int paren_count = 0;
            for (int j = i; code[j] != ')'; j++)
            {
                if (code[j] == '(')
                {
                    paren_count++;
                }
            }
            if (paren_count == 0)
            {
                code[i] = ')';
            }
        }
    }
}

void remove_whitespace(char *code)
{
    int i = 0;
    for (i = 0; code[i] != '\0'; i++)
    {
        if (code[i] == ' ' && code[i-1] == ' ')
        {
            code[i] = '\0';
        }
    }
}