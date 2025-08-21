//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *fp, char *filename, WordCount words[]) {
    char line[MAX_WORD_LEN];
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(words[i].word, token);
            words[i].count++;
            i++;
            if (i >= MAX_WORDS) {
                break;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void generate_report(WordCount words[], int num_words) {
    printf("Word Count Report:\n");
    printf("---------------------\n");
    printf("Total words: %d\n", num_words);
    printf("Most common words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    read_file(fp, argv[1], words);
    int num_words = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            num_words++;
        } else {
            break;
        }
    }

    generate_report(words, num_words);

    fclose(fp);
    return 0;
}