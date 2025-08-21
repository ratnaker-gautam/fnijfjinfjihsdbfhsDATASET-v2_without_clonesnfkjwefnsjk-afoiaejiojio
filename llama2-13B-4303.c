//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the first occurrence of a substring
int find_first_occurrence(char *haystack, char *needle) {
    int i, j;

    for (i = 0, j = strlen(haystack) - strlen(needle) + 1; i < j; i++) {
        if (strncmp(haystack + i, needle, strlen(needle)) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    char str2[] = "fox";
    char str3[] = "lazy";

    // Reverse the string
    reverse_str(str);
    printf("Reversed string: %s\n", str);

    // Find the first occurrence of the substring "fox"
    int fox_index = find_first_occurrence(str, str2);
    printf("First occurrence of 'fox': %d\n", fox_index);

    // Find the first occurrence of the substring "lazy"
    int lazy_index = find_first_occurrence(str, str3);
    printf("First occurrence of 'lazy': %d\n", lazy_index);

    return 0;
}