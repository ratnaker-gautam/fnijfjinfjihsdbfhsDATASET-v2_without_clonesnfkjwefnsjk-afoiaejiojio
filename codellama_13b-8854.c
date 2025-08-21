//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
// Romeo and Juliet Compression Algorithm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

typedef struct {
    int count;
    char ch;
} CharCount;

void count_chars(const char *str, CharCount *counts) {
    for (int i = 0; i < MAX_CHAR; i++) {
        counts[i].count = 0;
        counts[i].ch = 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        counts[(int)str[i]].count++;
    }
}

void compress(const char *str, char *compressed, int *size) {
    CharCount counts[MAX_CHAR];
    count_chars(str, counts);

    int i = 0;
    while (i < *size) {
        if (counts[(int)str[i]].count > 1) {
            compressed[i] = counts[(int)str[i]].ch;
            i++;
        } else {
            compressed[i] = str[i];
            i++;
        }
    }

    *size = i;
}

int main() {
    char str[] = "Romeo and Juliet";
    char compressed[100];
    int size = 100;

    compress(str, compressed, &size);

    printf("Compressed string: %s\n", compressed);
    printf("Compressed size: %d\n", size);

    return 0;
}