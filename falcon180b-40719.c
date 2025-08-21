//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void process_line(char* line, WordCount words[]) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strncpy(words[i].word, word, MAX_WORD_LEN - 1);
            words[i].word[MAX_WORD_LEN - 1] = '\0';
            words[i].count = 1;
        }
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE* fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        process_line(line, words);
    }

    fclose(fp);

    printf("Word Count:\n");
    for (int i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}