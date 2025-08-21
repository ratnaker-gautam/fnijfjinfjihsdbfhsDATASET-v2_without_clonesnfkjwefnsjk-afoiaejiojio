//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int word_compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency *word_table = NULL;
    int word_count = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read in words and count their frequencies
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LENGTH) {
                strcpy(word, token);
                for (i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                WordFrequency *found_word = bsearch(word, word_table, word_count, sizeof(WordFrequency), word_compare);
                if (found_word == NULL) {
                    word_table = realloc(word_table, sizeof(WordFrequency) * (word_count + 1));
                    strcpy(word_table[word_count].word, word);
                    word_table[word_count].frequency = 1;
                    word_count++;
                } else {
                    found_word->frequency++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by frequency
    qsort(word_table, word_count, sizeof(WordFrequency), word_compare);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_table[i].word, word_table[i].frequency);
    }

    // Free memory
    free(word_table);
    fclose(input_file);

    return 0;
}