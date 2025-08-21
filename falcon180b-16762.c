//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void process_line(char* line, Word words[MAX_WORDS]) {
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

void print_words(Word words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE* fp;
    char line[1000];
    Word words[MAX_WORDS];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), fp)!= NULL) {
        process_line(line, words);
    }

    fclose(fp);

    print_words(words);

    return 0;
}