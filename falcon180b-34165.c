//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *word;
    WordCount *word_counts;
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    word_counts = (WordCount *) malloc(sizeof(WordCount) * 1000);
    if (word_counts == NULL) {
        printf("Error allocating memory\n");
        fclose(fp);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;

            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            if (strlen(word) > 0) {
                int found = 0;

                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    strncpy(word_counts[num_words].word, word, MAX_WORD_LEN);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);

    return 0;
}