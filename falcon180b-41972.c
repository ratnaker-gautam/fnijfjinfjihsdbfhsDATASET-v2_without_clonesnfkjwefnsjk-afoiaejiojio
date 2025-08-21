//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}