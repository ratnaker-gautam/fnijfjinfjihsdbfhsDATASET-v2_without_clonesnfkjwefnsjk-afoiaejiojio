//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *fp, WordCount words[MAX_WORDS]) {
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, fp)) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i = 0;
            while (words[i].word[0]!= '\0' && strcmp(word, words[i].word)!= 0) {
                i++;
            }
            if (words[i].word[0] == '\0') {
                strcpy(words[i].word, word);
                words[i].count = 1;
            } else {
                words[i].count++;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }
}

void print_word_counts(WordCount words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    read_file(fp, words);

    fclose(fp);

    print_word_counts(words);

    return 0;
}