//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <string.h>

int main()
{
    char* html = "<html><head><title>Sample Page</title></head><body><h1>Welcome to My Page</h1><p>This is a sample paragraph.</p></body></html>";
    char* output = "";

    int i = 0, j = 0;
    while (html[i]!= '\0')
    {
        if (html[i] == '<' && html[i + 1] == '/' && html[i + 2] == 'b')
        {
            j = i + 2;
            while (html[j]!= '>' && html[j]!= '\0')
            {
                output += html[j];
                j++;
            }
            output += '\n';
            i = j + 1;
        }
        else if (html[i] == '<' && html[i + 1] == '/' && html[i + 2] == 'h')
        {
            j = i + 2;
            while (html[j]!= '>' && html[j]!= '\0')
            {
                output += html[j];
                j++;
            }
            output += '\n';
            i = j + 1;
        }
        else if (html[i] == '<' && html[i + 1] == '/' && html[i + 2] == 'p')
        {
            j = i + 2;
            while (html[j]!= '>' && html[j]!= '\0')
            {
                output += html[j];
                j++;
            }
            output += '\n';
            i = j + 1;
        }
        else if (html[i] == '<' && html[i + 1] == '/' && html[i + 2] == 't')
        {
            j = i + 2;
            while (html[j]!= '>' && html[j]!= '\0')
            {
                output += html[j];
                j++;
            }
            output += '\n';
            i = j + 1;
        }
        else
        {
            output += html[i];
            i++;
        }
    }

    printf("%s", output);
    return 0;
}