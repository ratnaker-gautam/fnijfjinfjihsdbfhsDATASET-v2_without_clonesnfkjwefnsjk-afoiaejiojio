//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char buffer[MAX_BUFFER_SIZE] = "";
    int i = 0;

    // Prompt the user to enter a string
    printf("Enter a string: ");

    // Read the user input character by character
    char ch = '\0';
    while (ch != '\n') {
        ch = getchar();

        // If the character is not a letter, discard it
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))) {
            continue;
        }

        // Add the character to the buffer
        buffer[i++] = ch;

        // If the buffer is full, flush it
        if (i == MAX_BUFFER_SIZE - 1) {
            flush(buffer);
            i = 0;
        }
    }

    // Flush the remaining characters in the buffer
    flush(buffer);

    // Print the sanitized string
    printf("Sanitized string: ");
    puts(buffer);

    return 0;
}

void flush(char *buffer) {
    int i = 0;
    while (buffer[i] != '\0') {
        buffer[i] = '\0';
        i++;
    }
}