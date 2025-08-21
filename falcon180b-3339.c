//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char* str;
    int count;
} word_count;

void init_word_count(word_count* wc, char* str) {
    wc->str = str;
    wc->count = 0;
}

bool is_word(char c) {
    return isalpha(c);
}

void count_words(word_count* wc) {
    char* str = wc->str;
    int count = wc->count;

    char* start = str;
    char* end = str;

    while (*end) {
        if (is_word(*end)) {
            end++;
        } else {
            if (end - start > 0) {
                count++;
            }
            start = end;
        }
    }

    if (end - start > 0) {
        count++;
    }

    wc->count = count;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening file: %s\n", argv[1]);
        return 2;
    }

    word_count wc;
    init_word_count(&wc, NULL);

    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        buffer[bytes_read] = '\0';
        wc.str = buffer;
        count_words(&wc);
    }

    printf("Total words: %d\n", wc.count);

    fclose(fp);

    return 0;
}