//Falcon-180B DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    if (wc1->count > wc2->count)
        return -1;
    else if (wc1->count < wc2->count)
        return 1;
    else
        return 0;
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[1024];
    char *word;
    WordCount words[26]; // assuming there are at most 26 unique words

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        exit(1);
    }

    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < 26; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == 26) {
                    strcpy(words[0].word, word);
                    words[0].count++;
                }
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(fp);

    qsort(words, 26, sizeof(WordCount), compare_words);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < 26; i++) {
        printf("%d. %s (%d occurrences)\n", i + 1, words[i].word, words[i].count);
    }

    return 0;
}