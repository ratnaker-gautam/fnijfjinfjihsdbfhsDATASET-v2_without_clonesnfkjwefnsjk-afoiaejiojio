//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 256

int main()
{
    char url[MAX_URL_LEN];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LEN, stdin);

    // Normalize the URL
    char normalized_url[MAX_URL_LEN];
    normalize_url(url, normalized_url);

    // Print the normalized URL
    printf("Normalized URL: %s\n", normalized_url);

    return 0;
}

void normalize_url(char *url, char *normalized_url)
{
    int i, j, len = 0;
    char ch;

    // Calculate the length of the URL
    for (i = 0; url[i] != '\0'; i++)
    {
        len++;
    }

    // Allocate memory for the normalized URL
    normalized_url = malloc(len + 1);

    // Copy the URL
    memcpy(normalized_url, url, len);

    // Normalize the URL
    for (i = 0; normalized_url[i] != '\0'; i++)
    {
        // Convert uppercase letters to lowercase
        normalized_url[i] = tolower(normalized_url[i]);

        // Remove special characters
        if (!isalnum(normalized_url[i]) && normalized_url[i] != '-')
        {
            normalized_url[i] = '\0';
        }
    }

    // Remove trailing slashes
    for (i = len - 1; normalized_url[i] == '/'; i--)
    {
        normalized_url[i] = '\0';
    }

    // Return the normalized URL
    return;
}