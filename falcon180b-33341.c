//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 1000
#define MAX_LINE_LENGTH 8192
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *word;
    int num_words = 0;
    WordFrequency words[MAX_NUM_WORDS];

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_words = 0;
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                break;
            }

            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long and will be truncated.\n", word);
                word_length = MAX_WORD_LENGTH;
            }

            strncpy(words[num_words].word, word, word_length);
            words[num_words].word[word_length] = '\0';
            words[num_words].frequency = 1;

            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total number of words: %d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}