//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    char *input_file = "input.txt";
    FILE *fp = fopen(input_file, "r");

    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int i = 0;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(words[num_words].word, token, len);
            words[num_words].word[len] = '\0';
            words[num_words].count++;
            num_words++;

            if (num_words == MAX_WORDS) {
                printf("Error: Reached maximum number of words.\n");
                exit(1);
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}