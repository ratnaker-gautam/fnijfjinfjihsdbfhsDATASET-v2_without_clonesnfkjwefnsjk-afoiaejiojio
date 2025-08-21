//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_string(char *str) {
    size_t len = strlen(str);
    char *start = str;
    char *end = start + len - 1;
    char temp;

    while (end > start) {
        temp = *end;
        *end = *start;
        *start = temp;
        start++;
        end--;
    }
}

// Function to remove duplicates from a string
char *remove_duplicates(char *str) {
    size_t len = strlen(str);
    char *start = str;
    char *end = start + len - 1;
    char *cur = start;
    char *prev = start;

    while (cur < end) {
        if (*cur != *prev) {
            *(prev + 1) = *cur;
            prev++;
        }
        cur++;
    }

    return start;
}

int main() {
    char str1[] = "Hello World";
    char str2[] = "Hello World Again";
    char str3[MAX_STR_LEN];

    // Example 1: Reverse a string
    printf("Original string: %s\n", str1);
    reverse_string(str1);
    printf("Reversed string: %s\n", str1);

    // Example 2: Remove duplicates from a string
    printf("Original string: %s\n", str2);
    str3[0] = '\0';
    strcat(str3, remove_duplicates(str2));
    printf("String after removing duplicates: %s\n", str3);

    return 0;
}