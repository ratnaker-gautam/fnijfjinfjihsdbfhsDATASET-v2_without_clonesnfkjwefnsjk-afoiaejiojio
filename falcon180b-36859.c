//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordFrequency *word_frequency_table;
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    word_frequency_table = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));
    if (word_frequency_table == NULL) {
        printf("Error: Could not allocate memory for word frequency table.\n");
        fclose(file);
        return 2;
    }

    while (fgets(line, 1000, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            word = strtok(NULL, ",.?!;:");

            if (strlen(word) > 0) {
                word[strcspn(word, "0123456789")] = '\0';
                if (strlen(word) > MAX_WORD_LENGTH) {
                    printf("Warning: Word \"%s\" truncated to %d characters.\n", word, MAX_WORD_LENGTH);
                }

                for (int i = 0; i < num_words; i++) {
                    if (strcmp(word_frequency_table[i].word, word) == 0) {
                        word_frequency_table[i].frequency++;
                        break;
                    }
                }

                if (num_words >= MAX_WORDS) {
                    printf("Warning: Reached maximum number of words.\n");
                    break;
                }

                strcpy(word_frequency_table[num_words].word, word);
                word_frequency_table[num_words].frequency = 1;
                num_words++;
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
    }

    free(word_frequency_table);
    return 0;
}