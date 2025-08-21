//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

// Function to copy a string with null termination
void strcpy_safe(char *dest, const char *src) {
    size_t src_len = strcspn(src, "\0");
    memcpy(dest, src, src_len);
    dest[src_len] = '\0';
}

// Function to concatenate two strings with null termination
void strcat_safe(char *dest, const char *src) {
    size_t dest_len = strcspn(dest, "\0");
    size_t src_len = strcspn(src, "\0");
    memcpy(dest + dest_len, src, src_len);
    dest[dest_len + src_len] = '\0';
}

// Function to reverse a string with null termination
void strrev_safe(char *str) {
    size_t len = strcspn(str, "\0");
    char *start = str;
    char *end = start + len - 1;
    while (end > start) {
        char temp = *end;
        *end = *start;
        *start = temp;
        start++;
        end--;
    }
}

int main() {
    char str1[] = "Hello, World!";
    char str2[] = " How are you?";
    char str3[MAX_STR_LEN];

    // Example 1: Copy a string with null termination
    strcpy_safe(str3, str1);
    printf("%s\n", str3);

    // Example 2: Concatenate two strings with null termination
    strcat_safe(str3, str2);
    printf("%s\n", str3);

    // Example 3: Reverse a string with null termination
    strrev_safe(str3);
    printf("%s\n", str3);

    return 0;
}