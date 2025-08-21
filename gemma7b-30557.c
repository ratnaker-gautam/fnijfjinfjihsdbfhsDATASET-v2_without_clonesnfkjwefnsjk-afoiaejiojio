//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 4096

void sanitize_input(char *buffer)
{
    int i, j, k, l, flag = 0;
    char tmp_buffer[MAX_BUFFER_SIZE];

    // Remove all non-ASCII characters
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (!isprint(buffer[i]))
        {
            flag = 1;
            break;
        }
    }

    // Convert all uppercase letters to lowercase
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (isupper(buffer[i]))
        {
            buffer[i] = tolower(buffer[i]);
        }
    }

    // Remove all leading and trailing whitespace
    k = 0;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (!isspace(buffer[i]))
        {
            tmp_buffer[k++] = buffer[i];
        }
    }

    // Copy the sanitized buffer to the original buffer
    memcpy(buffer, tmp_buffer, k);

    // Null-terminate the buffer
    buffer[k] = '\0';
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a message: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    sanitize_input(buffer);

    printf("Sanitized message: %s\n", buffer);

    return 0;
}