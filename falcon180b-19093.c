//Falcon-180B DATASET v1.0 Category: Database querying ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_WORDS 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

int cmp(const void* a, const void* b) {
    WordFreq* w1 = (WordFreq*)a;
    WordFreq* w2 = (WordFreq*)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE* fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[1024];
    char word[MAX_WORD_LEN];
    WordFreq words[MAX_NUM_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)) {
        char* p = line;
        while (*p!= '\0') {
            char c = tolower(*p);
            if (isalpha(c)) {
                if (num_words >= MAX_NUM_WORDS) {
                    printf("Max number of words reached.\n");
                    exit(1);
                }
                strcpy(word, "");
                while (isalpha(c)) {
                    strcat(word, c);
                    p++;
                    if (*p == '\0') break;
                    c = tolower(*p);
                }
                words[num_words].word[0] = '\0';
                strcpy(words[num_words].word, word);
                words[num_words].freq = 1;
                num_words++;
            }
            p++;
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(WordFreq), cmp);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].freq);
    }

    return 0;
}