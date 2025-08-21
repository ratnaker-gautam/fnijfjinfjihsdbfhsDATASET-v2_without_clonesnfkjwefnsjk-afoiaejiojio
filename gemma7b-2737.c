//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

typedef struct _Data {
    char buffer[MAX_BUFFER_SIZE];
    int position;
    int flags;
} Data;

Data data;

void sanitize_input(void) {
    char ch;
    int i = 0;

    // Eat the whitespace
    while (isspace((unsigned char)data.buffer[data.position])) {
        data.position++;
    }

    // Strip quotes and special characters
    while ((ch = data.buffer[data.position]) && ((ch >= '"') && (ch <= '`') || (ch >= '<') && (ch <= '>'))) {
        data.position++;
    }

    // Normalize case
    for (i = 0; data.buffer[i] && data.buffer[i] != '\0'; i++) {
        data.buffer[i] = tolower((unsigned char)data.buffer[i]);
    }

    // Remove extra whitespace
    i = 0;
    while (data.buffer[i] && isspace((unsigned char)data.buffer[i])) {
        data.buffer[i] = '\0';
    }
}

int main(void) {
    data.position = 0;
    data.flags = 0;

    printf("Enter a string: ");
    fgets(data.buffer, MAX_BUFFER_SIZE, stdin);

    sanitize_input();

    printf("Sanitized string: %s\n", data.buffer);

    return 0;
}