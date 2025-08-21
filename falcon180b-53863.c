//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE* file, WordCount* word_counts) {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_index = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* token = strtok(line, ",.!?:;\"'()[]{}<>");

        while (token!= NULL) {
            strcpy(word, token);

            if (word_index >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            WordCount* current_word_count = NULL;

            for (int i = 0; i < word_index; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    current_word_count = &word_counts[i];
                    break;
                }
            }

            if (current_word_count == NULL) {
                strcpy(word_counts[word_index].word, word);
                word_counts[word_index].count = 1;
                word_index++;
            } else {
                current_word_count->count++;
            }

            token = strtok(NULL, ",.!?:;\"'()[]{}<>");
        }
    }
}

void print_word_counts(WordCount* word_counts, int num_words) {
    printf("Word Counts:\n");

    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    read_file(file, word_counts);

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}