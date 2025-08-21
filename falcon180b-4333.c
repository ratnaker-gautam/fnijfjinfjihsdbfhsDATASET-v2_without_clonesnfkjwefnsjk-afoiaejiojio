//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_SIZE 1000000
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int word_count(FILE *file, WordCount *word_counts, int num_words) {
    char ch;
    char word[MAX_WORD_LENGTH];
    int i, j;
    int word_length;

    while ((ch = fgetc(file))!= EOF) {
        if (isalnum(ch)) {
            word[0] = tolower(ch);
            word_length = 1;

            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (word_length >= MAX_WORD_LENGTH) {
                    break;
                }

                word[word_length++] = tolower(ch);
            }

            word[word_length] = '\0';

            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    break;
                }

                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
        }
    }

    return num_words;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char **argv) {
    FILE *file;
    WordCount word_counts[MAX_WORDS];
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

    num_words = word_count(file, word_counts, num_words);

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}