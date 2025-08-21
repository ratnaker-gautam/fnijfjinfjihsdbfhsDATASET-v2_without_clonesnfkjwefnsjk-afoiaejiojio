//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void loadResume(char *filename, WordCount *word_counts) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *word;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    for (i = 0; i < MAX_WORD_SIZE; i++) {
        word_counts[i].word[0] = '\0';
        word_counts[i].count = 0;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            i = 0;
            while (word_counts[i].word[0]!= '\0' && strcmp(word, word_counts[i].word)!= 0) {
                i++;
            }
            if (word_counts[i].word[0] == '\0') {
                strncpy(word_counts[i].word, word, MAX_WORD_SIZE - 1);
                word_counts[i].word[MAX_WORD_SIZE - 1] = '\0';
            }
            word_counts[i].count++;
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(fp);
}

void displayWordCounts(WordCount *word_counts) {
    int i;

    for (i = 0; i < MAX_WORD_SIZE; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    WordCount word_counts[MAX_WORD_SIZE];
    int i;

    if (argc!= 3) {
        printf("Usage: %s <resume_file> <output_file>\n", argv[0]);
        return 1;
    }

    loadResume(argv[1], word_counts);
    displayWordCounts(word_counts);

    return 0;
}