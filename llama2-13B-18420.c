//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize each word in a string
void capitalize_words(char *str) {
    char *p, *q;

    for (p = str; *p != '\0'; p++) {
        if (*p == ' ' || *p == '\n') {
            q = p + 1;
            while (*q != ' ' && *q != '\0') {
                *p = toupper(*p);
                p++;
            }
        }
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    char *p, *q;
    int count[256];

    for (p = str; *p != '\0'; p++) {
        count[*p]++;
    }

    for (p = str; *p != '\0'; p++) {
        if (count[*p] > 1) {
            q = p + 1;
            while (*q != '\0' && *q == *p) {
                *q = '\0';
                q++;
            }
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    char *ptr;

    // Example 1: Reverse a string
    printf("Original string: %s\n", str);
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Example 2: Capitalize each word in a string
    printf("Original string: %s\n", str);
    capitalize_words(str);
    printf("Capitalized string: %s\n", str);

    // Example 3: Remove duplicates from a string
    printf("Original string: %s\n", str);
    remove_duplicates(str);
    printf("Duplicate-free string: %s\n", str);

    return 0;
}