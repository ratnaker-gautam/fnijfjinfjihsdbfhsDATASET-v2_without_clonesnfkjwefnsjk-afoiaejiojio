//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

void read_file(char *filename, WordCount words[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            char word[WORD_LEN] = {0};
            int i = 0;
            while (isalpha(ch)) {
                word[i++] = tolower(ch);
                ch = fgetc(file);
            }
            word[i] = '\0';

            int index = 0;
            while (index < MAX_WORDS && words[index].count > 0) {
                index++;
            }

            if (index < MAX_WORDS) {
                strcpy(words[index].word, word);
                words[index].count = 1;
            } else {
                printf("Word count limit reached\n");
            }
        }
    }

    fclose(file);
}

void count_words(WordCount words[], int start, int end) {
    if (start == end) {
        printf("%s: %d\n", words[start].word, words[start].count);
        return;
    }

    int mid = (start + end) / 2;
    count_words(words, start, mid);
    count_words(words, mid + 1, end);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    read_file(argv[1], words);

    count_words(words, 0, MAX_WORDS - 1);

    return 0;
}