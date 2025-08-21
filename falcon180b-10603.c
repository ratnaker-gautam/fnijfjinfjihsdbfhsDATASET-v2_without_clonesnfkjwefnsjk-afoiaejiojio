//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void process_line(char* line, WordCount words[MAX_WORDS]) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strncpy(words[MAX_WORDS - 1].word, word, MAX_WORD_LEN);
            words[MAX_WORDS - 1].count = 1;
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* fp;
    char line[1024];
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    while (fgets(line, sizeof(line), fp)!= NULL) {
        process_line(line, words);
    }

    fclose(fp);

    print_word_counts(words);

    return 0;
}