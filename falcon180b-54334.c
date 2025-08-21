//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

void process_line(char *line, WordCount words[]) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            if (strcmp(word, "experience") == 0 || strcmp(word, "education") == 0 || strcmp(word, "skills") == 0) {
                words[i].word = strdup(word);
                words[i].count = 1;
            }
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word!= NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *fp;
    char line[1024];
    WordCount words[MAX_WORDS];
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        process_line(line, words);
    }

    fclose(fp);

    print_word_counts(words);

    return 0;
}