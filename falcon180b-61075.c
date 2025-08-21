//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 50000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

bool is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void read_file(FILE* fp, Word* words) {
    char line[256];
    int i = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(words[i].word, word, len);
            words[i].word[len] = '\0';
            words[i].count = 0;
            i++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void count_words(char* filename, Word* words) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    read_file(fp, words);
    fclose(fp);
}

void print_word_counts(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    Word words[MAX_WORDS];
    count_words(argv[1], words);
    print_word_counts(words);
    return 0;
}