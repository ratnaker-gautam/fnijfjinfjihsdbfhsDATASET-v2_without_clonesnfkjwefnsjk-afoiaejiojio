//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    int line_number = 1;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Too many words! Increase MAX_WORDS.\n");
                    return 1;
                }
                strncpy(words[num_words].word, word, MAX_WORD_LENGTH);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
        line_number++;
    }

    fclose(file);

    printf("Word count for %s:\n", argv[1]);
    for (int i = 0; i < num_words; i++) {
        printf("%d. %s: %d\n", i + 1, words[i].word, words[i].count);
    }

    return 0;
}