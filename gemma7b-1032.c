//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

char sanitize_user_input(char *buffer)
{
    char *p = buffer;
    char *start = buffer;
    char ch;
    int i = 0;

    // Strip leading and trailing whitespace
    while (*p && (*p == ' ' || *p == '\t' || *p == '\n')) {
        p++;
    }

    // Remove all non-ASCII characters
    while ((ch = *p) && ch) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || (ch == '_') || (ch == '-'))) {
            p++;
        } else {
            i++;
            *start = p;
        }
    }

    // Return the sanitized string and its length
    return start - buffer + i;
}

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    // Get the user input
    printf("Enter a string: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize the user input
    int length = sanitize_user_input(buffer);

    // Print the sanitized string
    printf("Sanitized string: ");
    for (int i = 0; i < length; i++) {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    return 0;
}