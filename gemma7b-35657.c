//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void parse_c_syntax(char *buffer)
{
    int i = 0;
    char current_state = 'S';
    char previous_state = 'S';

    while (buffer[i] != '\0')
    {
        switch (current_state)
        {
            case 'S':
                if (buffer[i] == '{' || buffer[i] == '(')
                {
                    previous_state = current_state;
                    current_state = 'A';
                }
                else if (buffer[i] == '"')
                {
                    previous_state = current_state;
                    current_state = 'D';
                }
                else if (buffer[i] == '}')
                {
                    previous_state = current_state;
                    current_state = 'F';
                }
                else if (buffer[i] == ')')
                {
                    previous_state = current_state;
                    current_state = 'H';
                }
                else if (buffer[i] == ';')
                {
                    previous_state = current_state;
                    current_state = 'I';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;

            case 'A':
                if (buffer[i] == '}')
                {
                    previous_state = current_state;
                    current_state = 'S';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;

            case 'D':
                if (buffer[i] == '"')
                {
                    previous_state = current_state;
                    current_state = 'S';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;

            case 'F':
                if (buffer[i] == ')')
                {
                    previous_state = current_state;
                    current_state = 'S';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;

            case 'H':
                if (buffer[i] == ';')
                {
                    previous_state = current_state;
                    current_state = 'S';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;

            case 'I':
                if (buffer[i] == '{')
                {
                    previous_state = current_state;
                    current_state = 'A';
                }
                else if (buffer[i] == '(')
                {
                    previous_state = current_state;
                    current_state = 'A';
                }
                else if (buffer[i] == '"')
                {
                    previous_state = current_state;
                    current_state = 'D';
                }
                else if (buffer[i] == ')')
                {
                    previous_state = current_state;
                    current_state = 'H';
                }
                else if (buffer[i] == ';')
                {
                    previous_state = current_state;
                    current_state = 'S';
                }
                else
                {
                    printf("Syntax error\n");
                    exit(1);
                }
                break;
        }

        i++;
    }

    if (current_state != 'S')
    {
        printf("Syntax error\n");
        exit(1);
    }
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter C code: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    parse_c_syntax(buffer);

    printf("Syntax parsed successfully!\n");

    return 0;
}