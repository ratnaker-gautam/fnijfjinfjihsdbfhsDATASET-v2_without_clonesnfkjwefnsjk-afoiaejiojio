//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: energetic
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

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    int len;
    int i;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        len = strlen(line);
        for (i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                memset(word, 0, sizeof(word));
                strncat(word, &line[i], 1);
                while (isalpha(line[i])) {
                    strncat(word, &line[i], 1);
                    i++;
                }
                word[strlen(word) - 1] = '\0';

                for (int j = 0; j < num_words; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                }

                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    exit(1);
                }

                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    qsort(words, num_words, sizeof(WordCount), compare);

    printf("Total words: %d\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(fp);
    return 0;
}