//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>

void format_string(char *str)
{
    char *ptr = str;
    int len = strlen(str);

    // Remove unnecessary spaces
    while (ptr < str + len && *ptr == ' ')
    {
        ptr++;
    }

    // Add spaces after punctuation marks
    while (ptr < str + len)
    {
        if (*ptr == '.' || *ptr == ',' || *ptr == '!' || *ptr == '?')
        {
            ptr++;
            *ptr++ = ' ';
        }
        else
        {
            ptr++;
        }
    }

    // Capitalize first letter of each sentence
    ptr = str;
    while (*ptr)
    {
        if (*ptr == ' ')
        {
            ptr++;
            if (*ptr)
            {
                *ptr = toupper(*ptr);
            }
        }
    }

    // Print the formatted string
    printf("%s\n", str);
}

int main()
{
    char str[] = "This is a sample string with some punctuation marks! It also has a few sentences. The first sentence is short, while the second sentence is longer. The third sentence has a lot of punctuation marks.";

    format_string(str);

    return 0;
}