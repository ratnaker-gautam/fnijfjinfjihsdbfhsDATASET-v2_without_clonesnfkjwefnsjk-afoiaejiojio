//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read in words and count their occurrences
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char *p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words.\n");
                return 1;
            }
            strcpy(words[num_words].word, p);
            words[num_words].count = 1;
            num_words++;
            p = strtok(NULL, ",.?!;:");
        }
    }
    fclose(fp);

    // Sort words by count
    for (i = 0; i < num_words - 1; i++) {
        int j;
        for (j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print misspelled words
    for (i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("Possible misspelling: %s\n", words[i].word);
        }
    }

    return 0;
}