//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MAX_LINES 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINES];
    int line_number = 0;
    int total_words = 0;
    WordCount words[MAX_WORDS];

    while (fgets(line, MAX_LINES, file)!= NULL) {
        line_number++;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH - 1) {
                printf("Error: Word too long on line %d\n", line_number);
                return 1;
            }
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                printf("Error: Too many unique words on line %d\n", line_number);
                return 1;
            }
            total_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total words: %d\n", total_words);
    printf("Unique words:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}