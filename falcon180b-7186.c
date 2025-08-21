//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char *word;
    int count;
} WordCount;

bool is_word_char(char c) {
    return isalnum(c) || c == '-';
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LEN];
    char *word;
    char *delimiters = " \t\r\n\a";
    int num_words = 0;
    int max_word_len = 0;
    WordCount word_counts[MAX_WORD_COUNT];

    memset(word_counts, 0, sizeof(word_counts));

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        num_words = 0;
        word = strtok(line, delimiters);

        while (word!= NULL) {
            if (is_word_char(word[0])) {
                int word_len = strlen(word);

                if (word_len > max_word_len) {
                    max_word_len = word_len;
                }

                for (int i = 0; i < MAX_WORD_COUNT; i++) {
                    if (strcmp(word, word_counts[i].word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
            }

            word = strtok(NULL, delimiters);
            num_words++;
        }
    }

    fclose(input_file);

    printf("Total number of words: %d\n", num_words);
    printf("Average word length: %.2f\n", (float)max_word_len / num_words);

    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}