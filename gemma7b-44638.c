//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

int main()
{
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    scanf("%s", url);

    // Normalize the URL
    char normalized_url[MAX_URL_LENGTH];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    int i = 0;
    int j = 0;

    // Allocate memory for the normalized URL
    normalized_url = malloc(MAX_URL_LENGTH);

    // Iterate over the input URL
    for (i = 0; url[i] != '\0'; i++)
    {
        // Ignore spaces and special characters
        if (!isalnum(url[i]) && url[i] != '-' && url[i] != '_')
        {
            continue;
        }

        // Convert uppercase letters to lowercase
        if (isupper(url[i]))
        {
            url[i] = tolower(url[i]);
        }

        // Append the character to the normalized URL
        normalized_url[j++] = url[i];
    }

    // Null-terminate the normalized URL
    normalized_url[j] = '\0';
}