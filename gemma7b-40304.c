//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

char sanitize_input(char *buffer) {
    char *p = buffer;
    char *q = buffer;
    int flags = 0;

    while (*p) {
        if (flags & 0x1) {
            if (*p >= 'a' && *p <= 'z') {
                *q = *p;
                flags |= 0x2;
            } else if (*p >= 'A' && *p <= 'Z') {
                *q = *p;
                flags |= 0x2;
            } else if (*p >= '0' && *p <= '9') {
                *q = *p;
                flags |= 0x2;
            } else if (*p == '_') {
                *q = *p;
                flags |= 0x2;
            } else {
                flags |= 0x4;
            }
        } else {
            if (*p == '"') {
                flags |= 0x1;
            } else if (*p == '\\') {
                flags |= 0x1;
            } else if (*p == ' ') {
                flags |= 0x1;
            } else if (*p == '\n') {
                flags |= 0x1;
            } else if (*p == '\t') {
                flags |= 0x1;
            } else if (*p == '\r') {
                flags |= 0x1;
            } else if (*p == '\0') {
                flags |= 0x1;
            } else {
                *q = *p;
                flags |= 0x2;
            }
        }

        p++;
        q++;
    }

    return flags;
}

int main() {
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter a message: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    int flags = sanitize_input(buffer);

    if (flags & 0x4) {
        printf("Error: Invalid characters.\n");
    } else {
        printf("Sanitized message: %s\n", buffer);
    }

    return 0;
}