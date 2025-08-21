//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *fp;
    char line[1000];
    char *token;
    struct Word words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Too many words in the resume\n");
                exit(1);
            }
            strcpy(words[num_words++].word, token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Resume Parsing Results:\n");
    printf("-------------------------\n");
    printf("Total number of words: %d\n", num_words);
    printf("Most frequent words:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}