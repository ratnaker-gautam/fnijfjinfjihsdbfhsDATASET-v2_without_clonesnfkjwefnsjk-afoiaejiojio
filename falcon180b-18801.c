//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 2000
#define MAX_LEN 100

struct word_freq {
    char word[MAX_LEN];
    int freq;
};

int word_compare(const void *a, const void *b) {
    struct word_freq *w1 = (struct word_freq *)a;
    struct word_freq *w2 = (struct word_freq *)b;

    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *fp;
    char ch, word[MAX_LEN];
    int i = 0, j = 0;
    struct word_freq words[MAX_WORDS];

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else {
            word[i] = '\0';
            if (i > 0) {
                if (j < MAX_WORDS) {
                    strcpy(words[j].word, word);
                    words[j].freq = 1;
                    j++;
                } else {
                    printf("Maximum words limit reached\n");
                }
            }
            i = 0;
        }
    }

    fclose(fp);
    qsort(words, j, sizeof(struct word_freq), word_compare);
    printf("Word\tFrequency\n");

    for (i = 0; i < j; i++) {
        printf("%s\t%d\n", words[i].word, words[i].freq);
    }

    return 0;
}