//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: single-threaded
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "function main() {}";
    int i = 0;
    int state = 0;
    char currentWord[20] = "";

    for (i = 0; str[i] != '\0'; i++)
    {
        switch (state)
        {
            case 0:
                if (str[i] == 'f' || str[i] == 'F')
                {
                    state = 1;
                    currentWord[0] = str[i];
                }
                else
                {
                    currentWord[0] = str[i];
                    state = 2;
                }
                break;
            case 1:
                if (str[i] == 'u' || str[i] == 'U')
                {
                    state = 2;
                    currentWord[1] = str[i];
                }
                else
                {
                    state = 0;
                    printf("Word: %s\n", currentWord);
                    currentWord[0] = str[i];
                    state = 2;
                }
                break;
            case 2:
                if (str[i] == '{' || str[i] == '}')
                {
                    state = 0;
                    printf("Word: %s\n", currentWord);
                    currentWord[0] = str[i];
                }
                else
                {
                    currentWord[i - 1] = str[i];
                }
                break;
        }
    }

    return 0;
}