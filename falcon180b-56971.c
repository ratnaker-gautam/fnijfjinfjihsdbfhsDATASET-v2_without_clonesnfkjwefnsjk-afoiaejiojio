//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000 // maximum length of input string

// function to remove duplicates from a string
void remove_duplicates(char *str) {
    char *ptr = str;
    int i = 0;

    while (*ptr) {
        if (i == 0 || *(ptr - 1)!= *ptr) { // check for duplicate
            str[i] = *ptr;
            i++;
        }
        ptr++;
    }
    str[i] = '\0'; // add null terminator
}

// function to compress a string
void compress(char *src, char *dest) {
    char *ptr = src;
    char *start = dest;

    // remove duplicates
    remove_duplicates(src);

    // count the number of characters in the compressed string
    int count = strlen(src);

    // compress the string
    while (*ptr) {
        if (*ptr == *start) { // check for duplicate
            count--; // decrement count
        } else {
            *start++ = *ptr; // add character to compressed string
            count++; // increment count
        }
        ptr++;
    }
    *start = '\0'; // add null terminator

    printf("Compressed string: %s\n", dest);
    printf("Length of compressed string: %d\n", count);
}

int main() {
    char input[MAX_LENGTH];
    char compressed[MAX_LENGTH];

    printf("Enter a string to compress:\n");
    fgets(input, MAX_LENGTH, stdin);

    // remove newline character from input string
    int len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[--len] = '\0';
    }

    compress(input, compressed);

    return 0;
}