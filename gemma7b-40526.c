//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int offset = 0;
    int state = 0;
    char current_token[MAX_BUFFER_SIZE];
    char previous_token[MAX_BUFFER_SIZE];

    printf("Enter C Syntax: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Tokenization Loop
    while (offset < strlen(buffer))
    {
        // State Machine Transitions
        switch (state)
        {
            case 0:
                // Start of Statement
                if (buffer[offset] == '{')
                {
                    state = 1;
                    strcpy(current_token, "{");
                }
                else if (buffer[offset] == ')')
                {
                    state = 2;
                    strcpy(current_token, "}");
                }
                else if (buffer[offset] == ';')
                {
                    state = 3;
                    strcpy(current_token, ";");
                }
                else
                {
                    state = 0;
                    strcpy(current_token, "");
                }
                break;

            case 1:
                // Inside Block
                if (buffer[offset] == '}')
                {
                    state = 0;
                    strcpy(previous_token, current_token);
                    strcpy(current_token, "}");
                }
                else
                {
                    state = 1;
                    strcpy(current_token, "");
                }
                break;

            case 2:
                // End of Block
                if (buffer[offset] == '}')
                {
                    state = 0;
                    strcpy(previous_token, current_token);
                    strcpy(current_token, "}");
                }
                else
                {
                    state = 2;
                    strcpy(current_token, "");
                }
                break;

            case 3:
                // End of Statement
                if (buffer[offset] == ';')
                {
                    state = 0;
                    strcpy(previous_token, current_token);
                    strcpy(current_token, ";");
                }
                else
                {
                    state = 3;
                    strcpy(current_token, "");
                }
                break;
        }

        // Increment Offset
        offset++;

        // Print Tokens
        if (strcmp(current_token, "") != 0)
        {
            printf("Token: %s\n", current_token);
        }

        // Save Previous Token
        if (strcmp(previous_token, "") != 0)
        {
            printf("Previous Token: %s\n", previous_token);
        }
    }

    return 0;
}