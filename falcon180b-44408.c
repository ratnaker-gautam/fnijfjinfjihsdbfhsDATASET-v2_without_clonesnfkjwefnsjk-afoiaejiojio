//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_strings(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    FILE* input_file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int word_length = strlen(token);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long.\n", token);
            } else {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, token) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }

                if (i == num_words) {
                    strcpy(word_counts[num_words].word, token);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}