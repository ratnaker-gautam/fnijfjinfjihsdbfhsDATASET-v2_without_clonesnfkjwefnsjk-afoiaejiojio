//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_WORD_LENGTH, input_file)!= NULL) {
        word = strtok(input_buffer, ",.?!;:\"'");

        while (word!= NULL) {
            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Skipped word '%s' because it exceeds maximum length.\n", word);
            } else {
                for (int i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }

                if (num_words >= MAX_WORDS) {
                    printf("Skipped word '%s' because maximum number of words reached.\n", word);
                } else {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(input_file);

    print_word_counts(word_counts, num_words);

    return 0;
}