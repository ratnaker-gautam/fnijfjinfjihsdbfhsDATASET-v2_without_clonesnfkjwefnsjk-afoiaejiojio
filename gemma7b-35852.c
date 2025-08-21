//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

int main()
{
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
    int i, len, valid = 0;

    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    len = strlen(url);
    for (i = 0; i < len; i++)
    {
        if (url[i] >= 'a' && url[i] <= 'z')
        {
            sanitized_url[i] = url[i] - 32;
        }
        else if (url[i] >= 'A' && url[i] <= 'Z')
        {
            sanitized_url[i] = url[i] - 32;
        }
        else if (url[i] >= '0' && url[i] <= '9')
        {
            sanitized_url[i] = url[i];
        }
        else if (url[i] == '/' || url[i] == '.' || url[i] == '_')
        {
            sanitized_url[i] = url[i];
        }
        else
        {
            valid = 1;
            break;
        }
    }

    if (valid)
    {
        printf("Error: Invalid URL.\n");
    }
    else
    {
        printf("Sanitized URL: %s\n", sanitized_url);
    }

    return 0;
}