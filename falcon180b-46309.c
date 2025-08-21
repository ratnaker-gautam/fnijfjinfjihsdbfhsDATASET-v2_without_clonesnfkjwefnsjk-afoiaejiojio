//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare(const void* a, const void* b) {
    Word* w1 = (Word*)a;
    Word* w2 = (Word*)b;
    return strcmp(w1->word, w2->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        char* token = strtok(line, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH - 1) {
                printf("Warning: word '%s' is too long and will be truncated.\n", token);
                len = MAX_WORD_LENGTH - 1;
            }
            strncpy(words[num_words].word, token, len);
            words[num_words].word[len] = '\0';
            words[num_words].count = 1;
            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                exit(1);
            }

            token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        }
    }

    qsort(words, num_words, sizeof(Word), compare);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}