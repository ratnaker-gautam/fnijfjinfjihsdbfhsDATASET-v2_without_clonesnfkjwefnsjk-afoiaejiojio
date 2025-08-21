//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    size_t buffer_size = 0;

    // Get user input
    printf("Enter a message: ");
    getline(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize input
    buffer_size = remove_special_characters(buffer);
    buffer_size = normalize_whitespace(buffer);
    buffer_size = remove_duplicate_words(buffer);

    // Print sanitized message
    printf("Sanitized message: %s", buffer);

    return 0;
}

int remove_special_characters(char *buffer)
{
    char *p = buffer;
    char *q = buffer;

    while (*p)
    {
        if (!isalnum(*p) && *p != '-' && *p != '_')
        {
            p++;
        }
        else
        {
            *q = *p;
            q++;
        }
    }

    *q = NULL;

    return q - buffer;
}

int normalize_whitespace(char *buffer)
{
    char *p = buffer;
    char *q = buffer;

    while (*p)
    {
        if (isspace(*p) && !isspace(*(p-1)))
        {
            *p = ' ';
        }
        else
        {
            *q = *p;
            q++;
        }
    }

    *q = NULL;

    return q - buffer;
}

int remove_duplicate_words(char *buffer)
{
    char *p = buffer;
    char *q = buffer;
    int word_count = 0;

    while (*p)
    {
        int word_is_new = 1;

        for (char *r = buffer; *r && *r != '\0'; r++)
        {
            if (strcmp(p, r) == 0)
            {
                word_is_new = 0;
            }
        }

        if (word_is_new)
        {
            *q = *p;
            q++;
            word_count++;
        }
    }

    *q = NULL;

    return word_count;
}