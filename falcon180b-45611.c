//Falcon-180B DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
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
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    WordCount words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while ((j = strcspn(line, " \t\n\r\f\v"))!= 0) {
            if (i >= MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }
            strcpy(word, &line[i]);
            word[j] = '\0';
            for (k = 0; k < strlen(word); k++) {
                if (!isalpha(word[k])) {
                    word[k] = tolower(word[k]);
                }
            }
            if (strlen(word) > 0) {
                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (k == MAX_WORDS) {
                    for (k = 0; k < MAX_WORDS; k++) {
                        if (strcmp(words[k].word, "") == 0) {
                            strcpy(words[k].word, word);
                            words[k].count = 1;
                            break;
                        }
                    }
                }
            }
            i += j + 1;
        }
    }

    // Sort words by frequency
    qsort(words, MAX_WORDS, sizeof(WordCount), compare);

    // Print results
    printf("Word count:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);

    return 0;
}