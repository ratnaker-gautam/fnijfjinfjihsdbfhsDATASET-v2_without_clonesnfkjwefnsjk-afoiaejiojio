//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#define MAX_LINE_LENGTH 4096
#define MAX_WORD_LENGTH 256
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *word_counts;
    int num_words;
} WordFrequency;

int is_alpha(char c) {
    return isalpha(c);
}

int compare_word_counts(const void *a, const void *b) {
    WordCount *wc1 = *(WordCount **)a;
    WordCount *wc2 = *(WordCount **)b;
    return wc2->count - wc1->count;
}

void free_word_count(WordCount *wc) {
    free(wc->word);
    free(wc);
}

void free_word_frequency(WordFrequency *wf) {
    for (int i = 0; i < wf->num_words; i++) {
        free_word_count(wf->word_counts + i);
    }
    free(wf->word_counts);
    free(wf);
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wf;
    wf.num_words = 0;
    wf.word_counts = NULL;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token;
        int word_count = 0;
        for (token = strtok(line, " \t\n\r\f\v"); token!= NULL; token = strtok(NULL, " \t\n\r\f\v")) {
            if (is_alpha(token[0])) {
                strcpy(word, token);
                word[strcspn(word, ".,!?;:")] = '\0';
                word[strcspn(word, "\"'")] = '\0';
                if (strlen(word) > 0) {
                    WordCount *wc = (WordCount *)malloc(sizeof(WordCount));
                    wc->word = strdup(word);
                    wc->count = word_count;
                    if (wf.num_words == MAX_NUM_WORDS) {
                        printf("Maximum number of words reached\n");
                        break;
                    }
                    wf.word_counts = (WordCount *)realloc(wf.word_counts, (wf.num_words + 1) * sizeof(WordCount));
                    wf.word_counts[wf.num_words] = *wc;
                    wf.num_words++;
                }
            }
            word_count++;
        }
    }

    fclose(fp);

    qsort(wf.word_counts, wf.num_words, sizeof(WordCount), compare_word_counts);

    for (int i = 0; i < wf.num_words; i++) {
        printf("%s: %d\n", wf.word_counts[i].word, wf.word_counts[i].count);
    }

    free_word_frequency(&wf);

    return 0;
}