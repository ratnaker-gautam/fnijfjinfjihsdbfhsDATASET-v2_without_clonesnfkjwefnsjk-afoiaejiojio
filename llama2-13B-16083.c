//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

void reverse_words(char *str) {
    char *ptr = str;
    char *end = str + strlen(str) - 1;
    while (ptr < end) {
        char temp = *ptr;
        *ptr = *end;
        *end = temp;
        ptr++;
        end--;
    }
}

void reverse_lines(char *str) {
    char *ptr = str;
    char *end = str + strlen(str) - 1;
    while (ptr < end) {
        char temp = *ptr;
        *ptr = *end;
        *end = temp;
        ptr++;
        end--;
        if (*ptr == '\n') {
            reverse_words(ptr + 1);
            ptr += strlen(ptr + 1) + 1;
        }
    }
}

int main() {
    char str[] = "This is a sample string with words and lines\nThis is another line";
    char *ptr = str;
    char *end = str + strlen(str) - 1;

    // Reverse the words in the string
    reverse_words(ptr);

    // Reverse the lines in the string
    reverse_lines(ptr);

    // Print the final string
    printf("%s\n", str);

    return 0;
}