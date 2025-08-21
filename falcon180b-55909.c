//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORDS];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_WORDS];
    char word[MAX_WORDS];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORDS, fp)!= NULL) {
        i = 0;
        while ((j = strcspn(line, ",.?!;:\"'"))!= strlen(line)) {
            if (i >= MAX_WORDS) {
                printf("Error: Word too long.\n");
                exit(1);
            }
            strncpy(word, &line[i], j);
            word[j] = '\0';
            i += j;
            if (isalpha(word[0])) {
                for (j = 0; j < num_words; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
        }
    }

    fclose(fp);

    printf("Total words: %d\n", num_words);
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}