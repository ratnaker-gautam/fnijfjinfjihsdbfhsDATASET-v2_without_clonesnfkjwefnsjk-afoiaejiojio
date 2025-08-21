//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_c_syntax(char *source_code)
{
    int state = 0;
    int i = 0;
    char current_token[255];
    char *p = source_code;

    while (p && *p)
    {
        switch (state)
        {
            case 0:
                if (*p == '{' || *p == '}')
                {
                    state = 1;
                }
                else if (*p == '}' || *p == ';')
                {
                    state = 2;
                }
                else if (*p == '"')
                {
                    state = 3;
                }
                else
                {
                    strcpy(current_token, p);
                    printf("Token: %s\n", current_token);
                    state = 0;
                }
                break;

            case 1:
                if (*p == '}')
                {
                    state = 0;
                }
                else
                {
                    strcpy(current_token, p);
                    printf("Token: %s\n", current_token);
                    state = 0;
                }
                break;

            case 2:
                if (*p == ';')
                {
                    state = 0;
                }
                else
                {
                    strcpy(current_token, p);
                    printf("Token: %s\n", current_token);
                    state = 0;
                }
                break;

            case 3:
                if (*p == '"')
                {
                    strcpy(current_token, p);
                    printf("Token: %s\n", current_token);
                    state = 0;
                }
                else
                {
                    p++;
                }
                break;
        }

        p++;
    }

    printf("End of Parsing\n");
}

int main()
{
    char source_code[] = "int main() { printf(\"Hello, world!\"); }";
    parse_c_syntax(source_code);

    return 0;
}