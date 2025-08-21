//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    char line[1024];
    int word_count = 0;
    WordFrequency words[MAX_WORDS];

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v.,!?:;\"'()[]{}<>");
        while (token!= NULL) {
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == word_count) {
                if (word_count >= MAX_WORDS) {
                    printf("Error: too many unique words in file\n");
                    exit(1);
                }
                strcpy(words[word_count].word, token);
                words[word_count].count = 1;
                word_count++;
            }
            token = strtok(NULL, " \t\n\r\f\v.,!?:;\"'()[]{}<>");
        }
    }

    fclose(fp);

    printf("Word frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}