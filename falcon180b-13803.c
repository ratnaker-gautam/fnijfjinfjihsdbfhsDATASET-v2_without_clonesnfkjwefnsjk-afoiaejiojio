//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

struct word_t {
    char word[MAX_WORD_LEN];
    int freq;
};

int main() {
    FILE *fp;
    char line[1000];
    char *token;
    struct word_t words[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open spam.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].freq = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    for (i = 0; i < num_words; i++) {
        if (words[i].freq > 1) {
            printf("%s: %d\n", words[i].word, words[i].freq);
        }
    }

    return 0;
}