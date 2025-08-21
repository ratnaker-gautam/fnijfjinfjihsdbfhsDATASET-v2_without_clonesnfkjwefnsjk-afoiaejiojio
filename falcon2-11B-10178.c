//Falcon2-11B DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sanitize URL
void sanitize_url(char* url)
{
    // Check if URL is empty
    if (url == NULL || strlen(url) == 0)
    {
        printf("URL is empty or NULL.\n");
        return;
    }

    // Replace '//' with '/'
    url[strlen(url) - 1] = '/';

    // Remove leading and trailing '/'
    if (url[0] == '/')
    {
        url++;
    }
    if (url[strlen(url) - 1] == '/')
    {
        url[strlen(url) - 1] = '\0';
    }

    // Remove 'http://' or 'https://' if present
    if (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0)
    {
        url += 7;
    }

    // Remove '://' if present
    if (strncmp(url, "://", 3) == 0)
    {
        url += 3;
    }

    // Remove '/.' or './' if present
    if (strncmp(url, "/.", 2) == 0 || strncmp(url, "./", 2) == 0)
    {
        url += 2;
    }

    // Remove '//' if present
    if (strncmp(url, "//", 2) == 0)
    {
        url += 2;
    }

    // Remove '/./' or './/' if present
    if (strncmp(url, "/./", 3) == 0 || strncmp(url, "./", 2) == 0)
    {
        url += 3;
    }

    // Remove '//' if present
    if (strncmp(url, "//", 2) == 0)
    {
        url += 2;
    }

    // Replace all '/' with '%2F'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '/')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = 'F';
        }
    }

    // Replace all '.' with '%2E'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '.')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = 'E';
        }
    }

    // Replace all '+' with '%2B'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '+')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = 'B';
        }
    }

    // Replace all '=' with '%3D'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '=')
        {
            url[i] = '%';
            url[i + 1] = '3';
            url[i + 2] = 'D';
        }
    }

    // Replace all '&' with '%26'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '&')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '6';
        }
    }

    // Replace all '(' with '%28'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '(')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '8';
        }
    }

    // Replace all ')' with '%29'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == ')')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '9';
        }
    }

    // Replace all '#' with '%23'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '#')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '3';
        }
    }

    // Replace all '?' with '%3F'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '?')
        {
            url[i] = '%';
            url[i + 1] = '3';
            url[i + 2] = 'F';
        }
    }

    // Replace all '*' with '%2A'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '*')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = 'A';
        }
    }

    // Replace all '$' with '%24'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '$')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '4';
        }
    }

    // Replace all '%' with '%25'
    for (int i = 0; i < strlen(url); i++)
    {
        if (url[i] == '%')
        {
            url[i] = '%';
            url[i + 1] = '2';
            url[i + 2] = '5';
        }
    }

    // Print sanitized URL
    printf("Sanitized URL: %s\n", url);
}

int main()
{
    char url[100];

    // Get URL from user
    printf("Enter URL: ");
    fgets(url, sizeof(url), stdin);

    // Sanitize URL
    sanitize_url(url);

    return 0;
}