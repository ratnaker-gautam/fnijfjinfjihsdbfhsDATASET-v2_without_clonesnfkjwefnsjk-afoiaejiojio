//Falcon-180B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *input_file;
    char line[1000];
    int line_count = 0;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        line_count++;
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';
        // Convert to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }
        // Count words
        char *word_start = line;
        char *word_end = strtok(line, ",.!?;:\"'");
        while (word_end!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Warning: Maximum number of words (%d) exceeded.\n", MAX_WORDS);
                break;
            }
            strncpy(words[num_words].word, word_start, MAX_WORD_LENGTH);
            words[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
            words[num_words].count = 1;
            num_words++;
            word_start = word_end + 1;
            word_end = strtok(NULL, ",.!?;:\"'");
        }
    }

    // Sort words alphabetically
    qsort(words, num_words, sizeof(WordCount), compare_words);

    // Print word count
    printf("Total words: %d\n", line_count);
    printf("Unique words: %d\n", num_words);
    printf("Most frequent word: %s (%d occurrences)\n", words[0].word, words[0].count);

    // Print word frequency
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(input_file);
    return 0;
}