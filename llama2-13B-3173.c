//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>

#define MAX_STR_LEN 50

void reverse_words(char *str) {
    char *p = str;
    char *q = str + strlen(str) - 1;
    while (p < q) {
        char temp = *p;
        *p = *q;
        *q = temp;
        p++;
        q--;
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    char *ptr;

    // Reverse the words in the string
    reverse_words(str);

    // Print the original string
    printf("Original string: %s\n", str);

    // Print the reversed string
    printf("Reversed string: %s\n", str);

    // Find the first palindrome in the string
    ptr = str;
    while (*ptr != '\0') {
        if (tolower(*ptr) == tolower(*(ptr + 1))) {
            printf("First palindrome: %c%c\n", *ptr, *(ptr + 1));
            break;
        }
        ptr++;
    }

    // Replace all occurrences of "the" with "teh"
    ptr = str;
    while (*ptr != '\0') {
        if (tolower(*ptr) == 't' && tolower(*(ptr + 1)) == 'h' && tolower(*(ptr + 2)) == 'e') {
            *ptr = 't';
            *(ptr + 1) = 'e';
            *(ptr + 2) = 'h';
        }
        ptr++;
    }

    // Print the final string
    printf("Final string: %s\n", str);

    return 0;
}