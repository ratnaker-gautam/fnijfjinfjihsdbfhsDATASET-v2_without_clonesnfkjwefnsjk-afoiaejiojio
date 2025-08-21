//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 1024

void reverse_words(char *str) {
    char *start = str;
    char *end = str + strlen(str);
    char *word_start = NULL;
    char *word_end = NULL;

    while (start < end) {
        word_start = start;
        word_end = strchr(start, ' ');

        if (word_end != NULL) {
            *word_end = '\0';
            reverse_string(word_start, word_end - word_start);
            *word_end = ' ';
        }

        start = word_end + 1;
    }
}

void reverse_string(char *start, char *end) {
    char temp = '\0';
    char *mid = NULL;

    if (start < end) {
        mid = start + (end - start) / 2;
        while (start < mid) {
            temp = *start;
            *start = *mid;
            *mid = temp;
            start++;
            mid++;
        }
        while (start < end) {
            temp = *start;
            *start = *mid;
            *mid = temp;
            start++;
            mid++;
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog";
    reverse_words(str);
    printf("%s\n", str);
    return 0;
}