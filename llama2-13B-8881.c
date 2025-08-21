//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 1024

void safe_strcpy(char *dest, const char *src) {
    size_t src_len = strlen(src);
    if (dest == NULL || src_len > MAX_STRING_LENGTH) {
        return;
    }
    strcpy(dest, src);
}

void safe_strcat(char *dest, const char *src) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);
    if (dest == NULL || src_len > MAX_STRING_LENGTH) {
        return;
    }
    strcat(dest, src);
}

void safe_strncat(char *dest, const char *src, size_t num) {
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);
    if (dest == NULL || src_len > MAX_STRING_LENGTH || num > dest_len) {
        return;
    }
    strncat(dest, src, num);
}

void safe_strtok(char *str, const char *delim) {
    char *token = strtok(str, delim);
    if (token == NULL) {
        return;
    }
    safe_strcpy(str, token);
}

int main() {
    char str[] = "Hello, world!";
    char *ptr = str;

    // Example 1: Safe strcpy
    safe_strcpy(ptr, "ABC");
    printf("Result: %s\n", ptr);

    // Example 2: Safe strcat
    safe_strcat(ptr, " DEF");
    printf("Result: %s\n", ptr);

    // Example 3: Safe strncat
    safe_strncat(ptr, " GHI", 5);
    printf("Result: %s\n", ptr);

    // Example 4: Safe strtok
    safe_strtok(ptr, " ");
    printf("Result: %s\n", ptr);

    return 0;
}