//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <string.h>

void beautify(char *str)
{
    char *p = str;
    char ch;
    int indent = 0;
    int state = 0;

    while ((ch = *p) != '\0')
    {
        switch (state)
        {
            case 0:
                if (ch == '{' || ch == '[')
                {
                    indent++;
                    state = 1;
                }
                break;
            case 1:
                if (ch == '}' || ch == ']')
                {
                    indent--;
                    state = 0;
                }
                break;
            case 2:
                if (ch == ';')
                {
                    indent--;
                    state = 0;
                }
                break;
            default:
                break;
        }

        printf("%*c", indent, ch);
    }

    printf("\n");
}

int main()
{
    char str[] = "{\nint a = 10;\n\nprintf(\"Hello, world!\");\n}\n";

    beautify(str);

    return 0;
}