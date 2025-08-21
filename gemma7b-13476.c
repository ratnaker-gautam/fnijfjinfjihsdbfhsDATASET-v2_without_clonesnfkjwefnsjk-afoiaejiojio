//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 512

void sanitize_url(char *url)
{
    char *p = url;
    char *q = url;
    int flag = 0;

    // Remove all leading and trailing spaces
    while (*p && isspace(*p))
        p++;

    // Convert all uppercase letters to lowercase
    while (*p)
    {
        *p = tolower(*p);
        p++;
    }

    // Remove all special characters and spaces
    while (*q)
    {
        if (!isalnum(*q) && *q != '-' && *q != '_')
        {
            flag = 1;
            break;
        }
        q++;
    }

    // If there are any special characters, remove the entire URL
    if (flag)
    {
        *url = NULL;
    }

    // Remove all consecutive spaces
    p = url;
    while (*p && isspace(*p) && *(p + 1) && isspace(*(p + 1)))
        p++;

    // Return the sanitized URL
    return;
}

int main()
{
    char url[MAX_URL_LENGTH] = "This is an example URL with special characters and spaces!";

    sanitize_url(url);

    printf("Sanitized URL: %s\n", url);

    return 0;
}