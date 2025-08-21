//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;
        while ((p = strtok(p, " \t\n\r\f\v"))!= NULL) {
            int len = strlen(p);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(word, p, len);
            word[len] = '\0';
            for (int i = 0; i < len; i++) {
                word[i] = tolower(word[i]);
            }
            struct word_count *wc = bsearch(word, words, num_words, sizeof(struct word_count), compare_words);
            if (wc == NULL) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    exit(1);
                }
                strncpy(wc->word, word, MAX_WORD_LENGTH);
                wc->count = 1;
                num_words++;
            } else {
                wc->count++;
            }
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}