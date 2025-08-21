//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 64
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compare_word_frequency(const void *a, const void *b) {
    WordFrequency *word_frequency_a = (WordFrequency *) a;
    WordFrequency *word_frequency_b = (WordFrequency *) b;

    return word_frequency_b->frequency - word_frequency_a->frequency;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int line_count = 0;
    WordFrequency *word_frequency_table[MAX_WORDS];

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;

        char *token = strtok(line, " \n\t\r\f\v,.?!;:");

        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }

            if (word_count >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }

            strcpy(word_frequency_table[word_count]->word, token);
            word_frequency_table[word_count]->frequency = 1;

            word_count++;

            token = strtok(NULL, " \n\t\r\f\v,.?!;:");
        }
    }

    qsort(word_frequency_table, word_count, sizeof(WordFrequency), compare_word_frequency);

    printf("Word frequency table:\n");

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_frequency_table[i]->word, word_frequency_table[i]->frequency);
    }

    fclose(file);

    return 0;
}