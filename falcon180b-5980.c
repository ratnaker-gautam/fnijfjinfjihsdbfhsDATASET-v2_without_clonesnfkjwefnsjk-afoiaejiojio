//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_wordcount(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[4096];
    char word[MAX_WORD_LENGTH];
    int count = 0;
    WordCount words[MAX_WORDS];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v.,?!;:\"'()[]{}<>");
        while (token!= NULL) {
            count = 0;
            memset(word, 0, sizeof(word));
            strcpy(word, token);
            while (isalpha(word[count])) {
                count++;
            }
            if (count > 0) {
                for (int i = 0; i < count; i++) {
                    word[i] = tolower(word[i]);
                }
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
            }
            token = strtok(NULL, " \t\r\n\f\v.,?!;:\"'()[]{}<>");
        }
    }

    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(WordCount), compare_wordcount);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10; i++) {
        printf("%s (%d)\n", words[i].word, words[i].count);
    }

    return 0;
}