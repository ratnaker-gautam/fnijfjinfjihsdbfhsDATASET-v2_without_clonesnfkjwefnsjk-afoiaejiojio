//Gemma-7B DATASET v1.0 Category: String manipulation ; Style: puzzling
#include <stdio.h>
#include <string.h>

void manipulate_string(char *str)
{
    char temp[1024] = "";
    int i = 0, j = 0, k = 0, flag = 0, count = 0;

    for (i = 0; str[i] != '\0'; i++)
    {
        switch (str[i])
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                temp[j++] = str[i] - 32;
                flag = 1;
                break;
            case 'A':
            case 'E':
            case 'I':
            case 'O':
            case 'U':
                temp[j++] = str[i] + 32;
                flag = 1;
                break;
            default:
                temp[j++] = str[i];
                break;
        }

        if (flag)
        {
            count++;
            flag = 0;
        }
    }

    str = temp;
    printf("Number of characters changed: %d\n", count);
    printf("Modified string: %s\n", str);
}

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog.";

    manipulate_string(str);

    return 0;
}