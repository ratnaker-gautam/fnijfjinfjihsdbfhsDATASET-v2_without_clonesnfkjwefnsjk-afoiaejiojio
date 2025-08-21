//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_file(FILE *file, WordCount *word_counts) {
    char ch;
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    bool in_word = false;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            in_word = true;
            word[word_length++] = tolower(ch);
        } else if (in_word) {
            in_word = false;
            word[word_length] = '\0';
            if (word_length > 0) {
                for (int i = 0; i < MAX_NUM_WORDS; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    } else if (i == MAX_NUM_WORDS - 1) {
                        strcpy(word_counts[i].word, word);
                        word_counts[i].count = 1;
                        break;
                    }
                }
            }
        }
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (strcmp(word_counts[i].word, "")!= 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    WordCount word_counts[MAX_NUM_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        strcpy(word_counts[i].word, "");
        word_counts[i].count = 0;
    }

    process_file(file, word_counts);
    print_word_counts(word_counts);

    fclose(file);
    return 0;
}