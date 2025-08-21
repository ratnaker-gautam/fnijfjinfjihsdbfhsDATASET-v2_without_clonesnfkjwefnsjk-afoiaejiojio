//Falcon-180B DATASET v1.0 Category: Educational ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read words from file and count their occurrences
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (num_words == MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            return 1;
        }
        words[num_words].count = 0;
        strcpy(words[num_words].word, line);
        num_words++;
    }

    // Sort words alphabetically
    for (i = 0; i < num_words - 1; i++) {
        int j;
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free memory
    for (i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);

    // Close file
    fclose(file);

    return 0;
}